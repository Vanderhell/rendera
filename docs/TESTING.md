# Testing

## Local commands

```sh
cmake -S . -B build -DRENDERA_BUILD_TESTS=ON -DRENDERA_STRICT_WARNINGS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DRENDERA_BUILD_TESTS=ON -DRENDERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```

The `CHECK` assertions in the new direct coverage test remain active independently of `NDEBUG`. Preserved legacy tests use `assert`; their test targets explicitly undefine `NDEBUG` in Debug and Release. CMake also builds each public header independently as C and checks aggregate inclusion/linkage from C++.

## Current test inventory

There are 18 implemented public callable APIs. `direct_api_coverage.c` calls all 18 directly and includes fixed-seed 100,000-iteration checks for cubic easing, ping-pong mapping and glyph row-byte arithmetic, plus representative boundaries and invalid inputs across all families. Four preserved tests remain enabled for binary run scanning and the three animation operations. Original module test sources and catalog files are byte-preserved under `tests/oracle/legacy_modules` and `tests/oracle/catalog`; a complete independent oracle migration for every module is not claimed.

## Results and limitations

Executed local strict test matrix (24/24 tests in each configuration):

- GCC 16.1.0 Debug and Release: PASS.
- MSVC 19.42.34444 Debug and Release: PASS.
- ClangCL 19.1.5 Debug and Release: PASS.
- Standalone Clang 22.1.8 GNU-driver build on Windows: NOT RUN; CMake compiler probe could not link because the installed environment lacks `oldnames.lib` and `msvcrtd.lib`.
- GCC ASan/UBSan: NOT RUN; this GCC distribution reports no sanitizer runtime libraries. WSL invocation is denied by the host environment. A ClangCL ASan probe also failed at configuration because the selected Debug CRT `/MDd` is incompatible with the installed sanitizer driver.
- GitHub Actions on commit `add483f6bdcecd562e70e804a3d7e292b189be76`: run `45836687692` ended in failure for all eight jobs before any step executed (`steps: []`). No remote build/test ran; remote CI result is **NOT RUN**. [Workflow](https://github.com/Vanderhell/rendera/actions/runs/45836687692).
- ESP32-S3 current revision: **HW NOT VERIFIED**.

The 24 checks comprise five enabled operation tests, 18 individually compiled public headers, and one C++ inclusion/link test. The direct API test calls all 18 public functions. It has representative boundaries and 100,000 deterministic iterations for cubic progress, ping-pong progress and glyph row byte calculations. It is not a complete independent mathematical oracle suite for every operation. The 58 archived module files were byte-verified before moving under `tests/oracle`; they are preserved but are not all enabled as tests in this CMake revision.

Additional integration checks passed: installed `find_package(Rendera)` C consumer, `add_subdirectory()` C consumer, direct-source strict C99 example, and whole-archive symbol inspection (18 exported symbols, all `rendera_` prefixed). These are local checks, not hardware or remote CI evidence.


## Post-alias-removal source validation

For source commit `f791ebecff57590830d2e8fc9c405299312bbef1`, removing the unused pre-release `include/rendera/legacy_compat.h` and setting the unreleased package version to 0.2.0:

- GCC 16.1.0 strict C99 Debug: 24/24 CTest PASS.
- GCC 16.1.0 strict C99 Release: 24/24 CTest PASS.
- ClangCL, MSVC, ASan, UBSan and ESP32-S3: not rerun for this change.
- Exact-commit Actions for documentation commit `b0f363e5e016de1565e2306f5af6bfb8fa6b193b`: run [46312887679](https://github.com/Vanderhell/rendera/actions/runs/46312887679), 8/8 jobs failed before steps because GitHub reports account payment/spending-limit status. Remote tests are NOT RUN.

The public 18-function `rendera_` API and its implementation were unchanged.
