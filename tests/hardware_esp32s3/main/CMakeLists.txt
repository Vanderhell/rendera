set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/anim_ease_cubic_inout_test.c"
"${ROOT}/tests/anim_ease_cubic_in_test.c"
"${ROOT}/tests/anim_pingpong_progress_test.c"
"${ROOT}/tests/binary_run_vertical_test.c"
"${ROOT}/tests/direct_api_coverage.c"
"${ROOT}/tests/consumers/add_subdirectory/main.c"
"${ROOT}/tests/consumers/find_package/main.c"
"${ROOT}/tests/test_support/q_mul_round_even.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/anim_ease_cubic_in_q.c"
"${ROOT}/src/anim_ease_cubic_inout_q.c"
"${ROOT}/src/anim_pingpong_progress_q.c"
"${ROOT}/src/binary_run_vertical_u32.c"
"${ROOT}/src/font_pixel_size_u32.c"
"${ROOT}/src/glyph_row_bytes_u32.c"
"${ROOT}/src/hsl_to_rgb_q.c"
"${ROOT}/src/hsv_to_rgb_q.c"
"${ROOT}/src/layout_center_i32.c"
"${ROOT}/src/layout_cover_aspect_i32.c"
"${ROOT}/src/layout_fit_aspect_i32.c"
"${ROOT}/src/layout_letterbox_i32.c"
"${ROOT}/src/layout_margin_apply_i32.c"
"${ROOT}/src/layout_padding_apply_i32.c"
"${ROOT}/src/text_cursor_x_i32.c"
"${ROOT}/src/text_line_count_u32.c"
"${ROOT}/src/text_width_sum_i32.c"
"${ROOT}/src/text_wrap_index_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/anim_ease_cubic_inout_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/anim_ease_cubic_in_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/anim_pingpong_progress_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/binary_run_vertical_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/direct_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/consumers/add_subdirectory/main.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/consumers/find_package/main.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
