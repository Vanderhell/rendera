# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; isolated candidate compiled, uploaded, and flash-verified by esptool.
- Arduino CLI reports 278,659 B program storage and 21,436 B global RAM.

## Differential runs

Viewport result/status matched an independent Python arbitrary-precision fit/floor/centering oracle.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3650c0de` | 210,008 | 0 | 126.73 | 4,520 |
| `0x3650c0df` | 210,008 | 0 | 124.89 | 4,788 |
| `0x3650c0e0` | 210,008 | 0 | 125.73 | 4,302 |

Total: 630,024 calls, zero mismatches. Each run covers all 160,000 positive `[1,20]^4` tuples, no-upscale and upscaled letterbox/pillarbox cases, odd bar placement, INT32_MAX and collapsed-dimension boundaries, null-output sentinel handling, and 50,000 seeded signed full-width inputs. Mean cost was 0.520–0.528 us at 240 MHz. Maximum observations may include interrupts and are not WCET bounds.

## Embedded use and conclusion

On-target results verify aspect-preserving viewport dimensions, integer-centered bars with odd spare pixels on the right/bottom, and failure atomicity. It is useful for image/video placement in LCD/OLED boxes. It does not choose bar color, resampling, or source crop. Candidate remains `SPECIALIZED` and isolated.
