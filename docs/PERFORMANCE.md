# Rendera Performance and memory

## Measured project-level evidence

- ESP32-S3 project marker: `RENDERA_ALL4_PASS`; project test firmware binary: 313904 bytes.
- Static RAM reported by the toolchain: 22184 bytes for the `WHOLE_SKETCH` scope; this includes the test sketch/runtime and is not an isolated library footprint.
- Per-API cycles and median/minimum/maximum timings: NOT MEASURED.
- Isolated library flash, isolated static RAM and measured stack high-water: NOT MEASURED.

Whole-test-firmware size must not be presented as library-only size. No per-operation timing or memory guarantee is claimed.
