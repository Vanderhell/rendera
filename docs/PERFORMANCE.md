# Performance and memory

No current-revision ESP32-S3 benchmark has been executed. GCC 16.1.0, MSVC 19.42.34444 and ClangCL 19.1.5 host builds passed Debug and Release tests, but they are not embedded performance measurements. Per-operation cycles, min/median/max timing, isolated flash contribution, static RAM contribution and stack usage are **NOT MEASURED**. Do not use the historical project-level firmware marker as a per-API measurement.

Production code has no dynamic allocation or operating-system dependency. Source-level operation counts vary by input length for raster and text scans; no measured timing guarantee is made. The library uses caller-owned input/output storage.
