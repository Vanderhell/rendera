# Testing

## Run the test suite

```sh
cmake -S . -B build -DRENDERA_BUILD_TESTS=ON -DRENDERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with CMAKE_BUILD_TYPE=Release for optimized validation. Test checks remain active in both configurations.

## Recorded results

| Compiler | Debug | Release | Source revision |
|---|---:|---:|---|
| GCC 16.1.0 | 24/24 PASS | 24/24 PASS | Current source revision |
| ClangCL 19.1.5 | 24/24 PASS | 24/24 PASS | Immediately preceding source revision |
| MSVC 19.42 | 24/24 PASS | 24/24 PASS | Immediately preceding source revision |

The direct coverage test calls all 18 public functions and includes 100,000 fixed-seed cases for selected operations. The CMake configuration also compiles public headers independently as C and checks aggregate C++ inclusion and linking. These tests are not exhaustive mathematical proof.

Installed package consumption, add_subdirectory integration, selected-source integration, and whole-archive linking passed local checks.

AddressSanitizer and UndefinedBehaviorSanitizer: NOT RUN. ESP32-S3 API validation: HW NOT VERIFIED. Per-function cycles and isolated flash, static RAM, and stack: NOT MEASURED.