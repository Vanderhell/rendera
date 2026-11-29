# Audit status

Status: **PARTIAL ? source/API productization is complete for this repository; full independent numerical and hardware gates remain open.**

- 18 implemented public callable APIs, all directly called by the enabled direct coverage test.
- Current public function bodies match the preserved original implementations after namespace normalization for 18/18 operations. The ping-pong interpolation helper was moved to private static-inline support; its arithmetic body was retained. No production arithmetic defect was confirmed and no mathematical algorithm was changed.
- Historical public headers were preserved byte-for-byte (56 files) under `tests/legacy_include_migration`; the generated `include/rendera/legacy_compat.h` alias layer was removed before a tagged release. 58 archived module files were also hash-verified before moving under `tests/oracle/legacy_modules`.
- GCC 16.1.0, MSVC 19.42.34444 and ClangCL 19.1.5 passed strict Debug and Release matrices, 24/24 CTest entries each. Independent public headers compile as C; aggregate inclusion and linking compile from C++.
- Installed `find_package` and `add_subdirectory` consumers, direct C99 selected-source integration, and whole-archive symbol inspection passed. Exactly 18 external production symbols were found, all in the `rendera_` namespace.
- Standalone Windows Clang GNU-driver configuration: NOT RUN because required Windows CRT import libraries are absent. ASan and UBSan: NOT RUN because available runtimes could not be linked; see `TESTING.md`.
- Exact-commit Actions run `45836687692` for `add483f6bdcecd562e70e804a3d7e292b189be76`: all eight jobs failed before running any steps; remote test execution is **NOT RUN**. [Workflow](https://github.com/Vanderhell/rendera/actions/runs/45836687692).
- ESP32-S3: **HW NOT VERIFIED**. Per-function timing and isolated flash/RAM/stack: **NOT MEASURED**.
- A full independent contract-by-contract oracle test suite has not yet been established for all operations. Existing historical test artifacts are preserved; only the four root tests and the new direct coverage test are registered.

This is not a release-readiness claim. Remaining collection-wide ownership and cross-library integration work also remains outside this repository audit.


## Follow-up: legacy alias removal

- Removed the unused generated `pc_` alias header from the installed public include tree; the supported 18-function namespaced API and implementation are unchanged.
- GCC 16.1.0 strict C99 Debug and Release: 24/24 CTest PASS for source commit `f791ebecff57590830d2e8fc9c405299312bbef1`.
- ClangCL, MSVC and sanitizers were not rerun for this follow-up. ESP32-S3 remains HW NOT VERIFIED.
- The follow-up documentation commit is pushed. Exact-commit Actions run [46312887679](https://github.com/Vanderhell/rendera/actions/runs/46312887679) failed before all eight jobs started because of account payment/spending-limit status; remote tests are NOT RUN.
