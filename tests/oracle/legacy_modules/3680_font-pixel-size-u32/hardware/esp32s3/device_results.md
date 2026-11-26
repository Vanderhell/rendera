# ESP32-S3 device validation — rm_font_pixel_size_u32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated implementation was compiled and uploaded. Arduino reports 278,467 bytes program storage and 21,436 bytes global/static RAM. The harness measures candidate cycles and uses a sentinel to check null-output rejection and overflow failure without writes.

## Differential test

Three deterministic runs compare against an independent Python arbitrary-precision product and nearest-even quotient oracle. Each run covers all 65,536 pairs for size and Q16.16 scale in 0..255; directed zero, identity, exact-half parity and overflow cases; and 50,000 seeded full-uint32 operand pairs with null-output cases.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3680c0de | 115,547 | 0 | 37.57 | 4,269 |
| 0x3680c0df | 115,547 | 0 | 38.33 | 4,153 |
| 0x3680c0e0 | 115,547 | 0 | 39.28 | 4,156 |
| Total | 346,641 | 0 | — | 4,269 |

Mean latency was 0.157–0.164 microseconds at 240 MHz. The maximum observed is not a WCET bound. All returned values and transactional failures matched the oracle, including the UINT32_MAX scale=1.0 case.

## Embedded use

Useful for font/UI size scaling when both the input and pixel result need the full unsigned 32-bit domain and the scale is Q16.16. It is deterministic, stateless, and allocation-free; the 64-bit product handles full operand ranges and nearest-even rounding. Signed Q multiplication suffices when results are constrained to int32. Callers must still define units, minimum readable size, and DPI policy; float-based host layout may be clearer when exact integer determinism is not required.
