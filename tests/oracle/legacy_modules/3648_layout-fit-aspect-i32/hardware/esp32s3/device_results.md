# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; candidate compiled, uploaded, and flash-verified by esptool.
- Arduino CLI reports 278,763 B program storage and 21,436 B global RAM.

## Differential runs

Compared result/status with an independent Python arbitrary-precision containment and floor-division oracle.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3648c0de` | 210,011 | 0 | 118.66 | 4,808 |
| `0x3648c0df` | 210,011 | 0 | 118.33 | 4,475 |
| `0x3648c0e0` | 210,011 | 0 | 118.36 | 3,981 |

Total: 630,033 calls, zero mismatches. Each run exhausts all 160,000 positive dimension tuples in `[1,20]^4`, then checks no-upscale, portrait/landscape fits, INT32_MAX dimensions, zero collapse, invalid/null/alias transactionality, and 50,000 seeded full-width signed inputs. Mean cost was 0.493–0.495 us at 240 MHz. Maximum samples may include interrupt effects and are not WCET guarantees.

## Embedded use and conclusion

On-target evidence verifies containment, no-upscale behavior, floor rounding, zero-collapse rejection, and output transactionality. It is useful for fitting icons/bitmaps within fixed display rectangles. Placement remains separate and an image/widget framework may already provide aspect fitting. Candidate remains `SPECIALIZED` and isolated.
