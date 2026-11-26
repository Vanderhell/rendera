# ESP32-S3 device validation — rm_text_line_count_u32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The candidate was compiled and uploaded. Arduino reported 278,643 bytes program storage and 152,508 bytes global/static RAM, including the harness's 32,768-element (128 KiB) unit-advance array used for a long-run call. The uploaded binary was 278,784 bytes. The harness captures call cycles and verifies the output sentinel on invalid zero-width and null-input cases.

## Differential test

Three deterministic runs were compared against a Python arbitrary-precision greedy-wrap oracle. Each contains directed empty/zero/exact-fit/overwide cases, a null input case, 2,000 seeded vectors of 16 full-uint32 advances, and an on-device 32,768-element sequence of unit advances at maximum width 100. Each run has 2,011 cases. The long-run result is exactly 328 lines (`ceil(32768/100)`).

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3668c0de | 2,011 | 0 | 872.67 | 1,047,736 |
| 0x3668c0df | 2,011 | 0 | 870.42 | 1,046,734 |
| 0x3668c0e0 | 2,011 | 0 | 874.57 | 1,043,609 |
| Total | 6,033 | 0 | — | 1,047,736 |

The long-run maximum is about 4.36 ms at 240 MHz; the mixed mean is dominated by short cases and should not be read as per-glyph cost. Maximum observed timing is not a WCET guarantee. All results matched the oracle.

## Embedded use

Useful for simple bitmap-font renderers that need a line count before allocating or scrolling a text region. The pass is O(count), allocation-free, and preserves overwide glyphs as their own line per contract. This does not parse words/newlines, handle shaping, or return break positions; use a text layout engine for prose. Ensure the caller's buffer length and runtime budget are valid. Tiny fixed displays may count locally while rendering.
