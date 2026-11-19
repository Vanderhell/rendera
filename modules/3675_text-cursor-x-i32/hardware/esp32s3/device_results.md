# ESP32-S3 device validation — rm_text_cursor_x_i32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated candidate was compiled and uploaded. Arduino reported 278,651 bytes program storage and 37,820 bytes global/static RAM, including the harness's 4,096-element signed unit-advance vector (16 KiB). Cycle counts surround the candidate call; invalid inputs are checked against an unchanged output sentinel.

## Differential test

Three seeded runs were compared with a Python arbitrary-precision prefix-sum oracle. Each run contains directed start/end cursor, signed kerning, both int32 coordinate overflow directions, invalid index and null-input cases; 300 seeded arrays of 64 full-int32 advances with valid cursors; and an on-device 4,096-term unit-advance prefix lookup. Each run has 309 calls. The long case returns exactly 4,096 from origin zero at the end cursor.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3675c0de | 309 | 0 | 684.87 | 72,363 |
| 0x3675c0df | 309 | 0 | 676.75 | 71,657 |
| 0x3675c0e0 | 309 | 0 | 676.98 | 71,756 |
| Total | 927 | 0 | — | 72,363 |

The long prefix scan takes about 0.30 ms at 240 MHz. Mixed mean is not per-element cost, and observed maxima are not WCET guarantees. All values and failure behavior matched.

## Embedded use

Useful for calculating one caret position in a compact glyph run with signed kerning without storing a prefix-position table. It is O(cursor_index), allocation-free, and supports negative origins/results with checked int32 output. For successive cursor movement, maintain a checked running coordinate; for repeated arbitrary queries, precompute prefix positions. It does not implement shaping clusters, ligature caret rules, bearings, or bidirectional text behavior. The caller must ensure the supplied buffer actually contains `count` advances.
