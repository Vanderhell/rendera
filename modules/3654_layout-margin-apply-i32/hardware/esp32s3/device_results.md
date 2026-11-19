# ESP32-S3 device validation — rm_layout_margin_apply_i32

Board: ESP32-S3 v0.2, 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reported 278,935 bytes of program storage and 21,436 bytes of global/static RAM (uploaded binary 279,088 bytes). The harness measures cycles around the call, initializes all four outputs with distinct sentinels, and checks that invalid inputs, null output pointers, and all six output-alias pairings fail without modifying them.

## Differential test

Three deterministic runs were compared against Python arbitrary-precision arithmetic. Each includes 59,049 combinations from origins -2/0/2, width/height 0..8, and each margin 0..2; directed int32 extremes/invalids; ten null/alias pointer arrangements; and 25,000 seeded full-int32 tuples. The reference checks signed output bounds and rejects margins producing negative extents.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3654c0de | 84,075 | 0 | 135.15 | 4,719 |
| 0x3654c0df | 84,075 | 0 | 133.03 | 4,720 |
| 0x3654c0e0 | 84,075 | 0 | 132.09 | 4,755 |
| Total | 252,225 | 0 | — | 4,755 |

Mean latency was 0.550–0.563 microseconds at 240 MHz. Maximum observed is not a WCET guarantee because interrupts can add outliers. All reference results and failure sentinels matched.

## Embedded use

Useful for checked inset rectangles in display widgets, safe-area layouts, and sensor panels where invalid negative sizes or excessive margins must be rejected atomically. No heap, table, or persistent state is used. The fixed additions/subtractions and checks are inexpensive on this target. It does not check the original rectangle's far edge and does not clip; a local formula is smaller for one-off use, while clipping layouts need a different explicit contract.
