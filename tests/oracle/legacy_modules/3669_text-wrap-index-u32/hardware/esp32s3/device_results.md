# ESP32-S3 device validation — rm_text_wrap_index_u32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

Compiled and uploaded the isolated implementation. Arduino reports 278,695 bytes program storage and 152,508 bytes global/static RAM, including a 128 KiB 32,768-element unit-advance array for long-input checks (uploaded binary 278,848 bytes). Cycle counts surround only the candidate call.

## Differential test

Three deterministic runs compare results with a Python arbitrary-precision greedy-wrap reference. Each run includes first/last/missing line, exact fit, overwide glyphs, zero advances, invalid width, null input, 500 seeded vectors of 64 full-uint32 advances with valid or first-missing line ordinals, and two 32,768-element device-resident queries. For the long run at width 100, line 327 begins at index 32,700; line 328 is absent. Each run has 511 calls.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3669c0de | 511 | 0 | 4,437.87 | 945,980 |
| 0x3669c0df | 511 | 0 | 4,406.77 | 945,986 |
| 0x3669c0e0 | 511 | 0 | 4,428.74 | 945,991 |
| Total | 1,533 | 0 | — | 945,991 |

Long-run lookup costs about 3.94 ms at 240 MHz; repeated line queries can be quadratic over a complete render. Maximum is observed only, not a WCET guarantee. All returned indices and failure sentinels matched.

## Embedded use

Useful when a constrained renderer needs one visible wrapped-line start and cannot keep a line-break table. It trades O(n) recomputation for constant auxiliary memory. For rendering many lines, compute breakpoints in one pass; for repeated random access, retain an index. This handles glyph advances only, not word breaks, shaping, or text parsing. Validate buffer extent and runtime budget at the call site.
