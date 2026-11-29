<p align="center"><img src="assets/banner.svg" alt="Rendera"></p>

# Rendera

Compact graphics and raster-oriented coordinate, color, and pixel operations.

## Capabilities

The library provides independent C functions for the operations represented by its public headers. It contains 18 implemented public C99 APIs for animation easing, raster scanning, color conversion, integer layout, glyph metrics, and text measurement. Functions use caller-owned memory and report invalid inputs through a boolean result. See the API reference for each operation?s exact limits and failure behavior.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Build and test

As a CMake dependency, use `add_subdirectory()` and link `Rendera::Rendera`, or install the package and call `find_package(Rendera CONFIG REQUIRED)`. Tests are opt-in and are not built when consumed by default.

```sh
cmake -S . -B build -DRENDERA_BUILD_TESTS=ON -DRENDERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For direct integration, include the header for each selected operation and compile its corresponding source file. CMake builds a static library and optional host tests.

## Validation status

The current source revision passes GCC 16.1.0 strict C99 Debug and Release, 24/24 CTest each. Clang, MSVC, ASan and UBSan have not rerun after removing the pre-release aliases. Current Actions run [46312887679](https://github.com/Vanderhell/rendera/actions/runs/46312887679) had 8/8 jobs blocked before steps by account payment/spending-limit status; remote tests are NOT RUN. The current product APIs have not yet completed the full independent contract and coverage review. The supported API is the 18-function `rendera_` namespace; pre-release `pc_` aliases are not installed. ESP32-S3 API-level validation for the current source revision: **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements: **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for the evidence and remaining scope.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
