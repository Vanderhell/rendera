# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; candidate compiled, uploaded, and flash-verified by esptool.
- Arduino CLI reports 278,847 B program storage and 21,436 B global RAM.

## Differential runs

Compared result/status with an independent Python arbitrary-precision scale comparison and ceil-division oracle.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3649c0de` | 210,012 | 0 | 291.64 | 4,909 |
| `0x3649c0df` | 210,012 | 0 | 264.65 | 4,877 |
| `0x3649c0e0` | 210,012 | 0 | 266.59 | 4,611 |

Total: 630,036 calls, zero mismatches. Each run includes all 160,000 positive dimension combinations in `[1,20]^4`, exact aspect ties, portrait/landscape crop, INT32_MAX and output-overflow cases, invalid/null/alias transactionality, and 50,000 seeded full-width signed inputs. Mean cost was 1.103–1.215 us at 240 MHz. Maximum observations may include interrupts and are not WCET bounds.

## Embedded use and conclusion

On-device results verify that both output dimensions cover the box, the chosen source aspect ratio is preserved with upward rounding, and unrepresentable dimensions fail without partial writes. It is useful for cover/center-crop image sizing where cropping is acceptable. Crop placement remains separate, and contain semantics should use the distinct fit helper. Candidate stays `SPECIALIZED` and isolated.
