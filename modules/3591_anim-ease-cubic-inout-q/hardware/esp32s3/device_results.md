# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; compile and upload passed; esptool verified the flashed image.
- Arduino CLI reports 278,483 B program storage and 21,436 B global RAM.

## Differential runs

Output/status compared against independent Python Fraction evaluation of the exact piecewise cubic and nearest-even rounding.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3591c0de` | 95,543 | 0 | 48.31 | 4,359 |
| `0x3591c0df` | 95,543 | 0 | 48.45 | 4,358 |
| `0x3591c0e0` | 95,543 | 0 | 49.06 | 4,653 |

Total: 286,629 calls, zero mismatches. Each run exhaustively checks all 65,537 valid normalized codes, invalid boundary values, null output with sentinel preservation, and 30,000 seeded full-width values. Mean cost is 0.201–0.204 us at 240 MHz. Maximum observed samples include interrupt/scheduling outliers and are not WCET guarantees. Stateless mapping; long-run drift test does not apply.

## Embedded use and conclusion

The full device domain matches the symmetric one-round curve, including the midpoint and endpoints. Its cost is small for timer-driven UI/LED transitions. It remains `SPECIALIZED` because it represents one curve and the project has no public easing family; the code stays research-only.
