# Audit summary

## Public API and build

- 18 callable public functions are declared under include/rendera/.
- CMake provides the static target Rendera::Rendera, installation, and package-consumer support.
- Each public function is called by the enabled direct-coverage test. Public headers compile individually as C and together in a C++ inclusion/link check.
- No production mathematical algorithm was changed in the documented validation work.

## Host validation

GCC 16.1.0 strict C99 Debug and Release passed 24/24 CTest entries on the current source revision. ClangCL 19.1.5 and MSVC 19.42 Debug and Release each passed 24/24 on the immediately preceding source revision. Installed-package and add_subdirectory consumers, selected-source integration, and whole-archive linking passed local checks.

The tests include 100,000 deterministic cases for selected operations; this does not establish exhaustive correctness for every API.

## Remaining limits

- AddressSanitizer and UndefinedBehaviorSanitizer: NOT RUN.
- Current ESP32-S3 API validation: HW NOT VERIFIED.
- Per-function timing and isolated flash, static RAM, and stack: NOT MEASURED.
- A complete independent mathematical oracle suite for every function is not established.