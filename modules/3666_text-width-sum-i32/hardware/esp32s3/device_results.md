# ESP32-S3 device validation — rm_text_width_sum_i32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reported 278,563 bytes program storage and 25,532 bytes global/static RAM; the additional 4,096 bytes are the harness's 1,024-element long-run input array. Each frame checks status and result/sentinel, with cycle count measured around the function.

## Differential test

Each of three deterministic runs includes 34 signed-edge vectors, empty input, null pointer with nonzero count, and a 1,024-element device-resident unit-advance long run, plus 2,000 seeded 16-term full-int32 vectors. Python arbitrary-precision summation is the independent oracle. Each run has 2,041 cases, all passing; the 1,024-term case returns exactly 1,024.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3666c0de | 2,041 | 0 | 284.47 | 19,961 |
| 0x3666c0df | 2,041 | 0 | 278.89 | 18,766 |
| 0x3666c0e0 | 2,041 | 0 | 280.72 | 19,958 |
| Total | 6,123 | 0 | — | 19,961 |

The large observed call maximum corresponds to the 1,024-term case. Ordinary means mix short and full-length vectors and are not per-element throughput; maximum is not a WCET guarantee. All result and failure-sentinel checks matched the Python oracle.

## Embedded use

Useful when a font renderer sums signed glyph advances and kerning before allocating or drawing a line, so negative or uint32-overflowing final widths are rejected. The operation is O(count), no-heap, and uses constant auxiliary state. Firmware must still ensure the input buffer actually contains `count` values and has an acceptable runtime bound. For tiny fixed strings, a local widened accumulator is simpler; this reports logical advance only, not ink bounds, shaping, bearings, or ligatures.
