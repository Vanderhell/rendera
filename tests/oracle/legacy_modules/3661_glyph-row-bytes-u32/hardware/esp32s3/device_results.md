# ESP32-S3 device validation — rm_glyph_row_bytes_u32

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated C implementation was compiled and uploaded. Arduino reported 278,475 bytes program storage and 21,436 bytes global/static RAM (uploaded binary 278,624 bytes). The harness measures cycle count around the call and checks that invalid bpp, overflow, and null output preserve the sentinel.

## Differential test

Three deterministic runs were compared with an independent Python arbitrary-precision `ceil(width*bpp/8)` oracle. Each run covers all 131,072 width/bpp pairs for width 0..4095 and bpp 1..32, ten directed uint32/bpp boundaries, and 100,000 seeded full-width cases (including invalid bpp and null-output cases).

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3661c0de | 231,082 | 0 | 43.07 | 6,249 |
| 0x3661c0df | 231,082 | 0 | 42.71 | 4,354 |
| 0x3661c0e0 | 231,082 | 0 | 43.39 | 4,274 |
| Total | 693,246 | 0 | — | 6,249 |

Mean latency was 0.178–0.181 microseconds at 240 MHz. Maximum observed is not a WCET guarantee; interruptions can create outliers. All success values and failure sentinels matched.

## Embedded use

Suitable for tightly packed monochrome or low-bit-depth font rows, icons, and bitmap transfers, where byte stride is exactly the ceiling of width times bpp. The operation is stateless and allocation-free; widening avoids product overflow and the ceiling avoids an overflow-prone `bits+7` formulation. Use a separate checked alignment step for DMA or padded row strides. It is unnecessary for byte-aligned formats or one-off local formulas.
