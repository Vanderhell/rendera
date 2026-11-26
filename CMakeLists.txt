cmake_minimum_required(VERSION 3.20)
project(Rendera VERSION 0.1.0 LANGUAGES C)

option(RENDERA_BUILD_TESTS "Build Rendera tests" OFF)
option(RENDERA_BUILD_EXAMPLES "Build Rendera examples" OFF)
option(RENDERA_STRICT_WARNINGS "Enable strict warnings for Rendera targets" ON)

set(RENDERA_SOURCES
  src/anim_ease_cubic_in_q.c src/anim_ease_cubic_inout_q.c
  src/anim_pingpong_progress_q.c src/binary_run_vertical_u32.c
  src/font_pixel_size_u32.c src/glyph_row_bytes_u32.c
  src/hsl_to_rgb_q.c src/hsv_to_rgb_q.c src/layout_center_i32.c
  src/layout_cover_aspect_i32.c src/layout_fit_aspect_i32.c
  src/layout_letterbox_i32.c src/layout_margin_apply_i32.c
  src/layout_padding_apply_i32.c src/text_cursor_x_i32.c
  src/text_line_count_u32.c src/text_width_sum_i32.c src/text_wrap_index_u32.c)
add_library(rendera STATIC ${RENDERA_SOURCES})
add_library(Rendera::Rendera ALIAS rendera)
set_target_properties(rendera PROPERTIES EXPORT_NAME Rendera)
target_compile_features(rendera PUBLIC c_std_99)
set_target_properties(rendera PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_include_directories(rendera PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
if(RENDERA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(rendera PRIVATE /W4 /WX)
  else()
    target_compile_options(rendera PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
install(TARGETS rendera EXPORT RenderaTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/rendera DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT RenderaTargets FILE RenderaTargets.cmake NAMESPACE Rendera:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Rendera)
configure_package_config_file(cmake/RenderaConfig.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/RenderaConfig.cmake INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Rendera)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/RenderaConfigVersion.cmake VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/RenderaConfig.cmake ${CMAKE_CURRENT_BINARY_DIR}/RenderaConfigVersion.cmake DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Rendera)

if(RENDERA_BUILD_EXAMPLES)
  add_executable(rendera_quick_start examples/quick_start.c)
  target_link_libraries(rendera_quick_start PRIVATE Rendera::Rendera)
endif()

if(RENDERA_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  set(RENDERA_LEGACY_INCLUDE ${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration)
  foreach(test_source IN ITEMS
      tests/direct_api_coverage.c tests/binary_run_vertical_test.c
      tests/anim_pingpong_progress_test.c tests/anim_ease_cubic_in_test.c
      tests/anim_ease_cubic_inout_test.c)
    get_filename_component(test_name "${test_source}" NAME_WE)
    add_executable(rendera_test_${test_name} ${test_source})
    target_link_libraries(rendera_test_${test_name} PRIVATE Rendera::Rendera)
    target_include_directories(rendera_test_${test_name} PRIVATE ${RENDERA_LEGACY_INCLUDE})
    if(MSVC)
      target_compile_options(rendera_test_${test_name} PRIVATE /W4 /WX /FI${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h)
      target_compile_definitions(rendera_test_${test_name} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
      target_compile_options(rendera_test_${test_name} PRIVATE -Wall -Wextra -Wpedantic -Werror -include${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h)
    endif()
    if(NOT test_source STREQUAL "tests/direct_api_coverage.c")
      target_sources(rendera_test_${test_name} PRIVATE tests/test_support/q_mul_round_even.c)
    endif()
    add_test(NAME "rendera_${test_name}" COMMAND rendera_test_${test_name})
  endforeach()

  file(GLOB RENDERA_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/rendera/rendera_*.h")
  foreach(header IN LISTS RENDERA_PUBLIC_HEADERS)
    get_filename_component(header_name "${header}" NAME)
    string(REPLACE "." "_" target_suffix "${header_name}")
    set(check_source "${CMAKE_CURRENT_BINARY_DIR}/header_${target_suffix}.c")
    file(WRITE "${check_source}" "#include <rendera/${header_name}>\nint main(void){return 0;}\n")
    add_executable("rendera_header_${target_suffix}" "${check_source}")
    target_link_libraries("rendera_header_${target_suffix}" PRIVATE Rendera::Rendera)
    if(MSVC)
      target_compile_options("rendera_header_${target_suffix}" PRIVATE /W4 /WX)
    else()
      target_compile_options("rendera_header_${target_suffix}" PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
    add_test(NAME "rendera_header_${target_suffix}" COMMAND "rendera_header_${target_suffix}")
  endforeach()
  add_executable(rendera_headers_cpp tests/headers_cpp.cpp)
  target_link_libraries(rendera_headers_cpp PRIVATE Rendera::Rendera)
  if(MSVC)
    target_compile_options(rendera_headers_cpp PRIVATE /W4 /WX)
  else()
    target_compile_options(rendera_headers_cpp PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
  add_test(NAME rendera_headers_cpp COMMAND rendera_headers_cpp)
endif()
