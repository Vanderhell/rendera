# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; compile and flash upload succeeded; esptool verified the flashed image.
- Arduino CLI reports 278,463 B program storage and 21,436 B global RAM.

## Differential runs

Every output/status was checked against an independent exact Fraction cube and nearest-even oracle.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3589c0de` | 95,543 | 0 | 40.47 | 4,612 |
| `0x3589c0df` | 95,543 | 0 | 39.06 | 4,155 |
| `0x3589c0e0` | 95,543 | 0 | 39.46 | 4,341 |

Total: 286,629 calls, zero mismatches. Each run exhausts all 65,537 valid normalized inputs and also checks out-of-domain values, null output with sentinel preservation, and 30,000 seeded full-width inputs (including invalid values). Mean execution cost is 0.163–0.169 us at 240 MHz. Maximum observed cycle values include interrupt/scheduling outliers and are not WCET guarantees. The operation is stateless, so long-run drift testing does not apply.

## Embedded use and conclusion

The complete device domain matches the single-rounding exact cubic curve. Its measured cost is small for embedded LED/UI ramps. It is curve-specific and does not provide LED gamma correction; applications needing a different curve should select or precompute that curve explicitly. Candidate remains `SPECIALIZED` and isolated.
