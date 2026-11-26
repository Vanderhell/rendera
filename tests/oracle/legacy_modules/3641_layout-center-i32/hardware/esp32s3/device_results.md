# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; isolated candidate compiled, uploaded, and flash-verified by esptool.
- Arduino CLI reports 278,583 B program storage and 21,436 B global RAM.

## Differential runs

Compared status/result with an independent Python arbitrary-precision oracle using floor division for `(parent-child)//2` and int32 range checking.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3641c0de` | 120,795 | 0 | 53.44 | 4,373 |
| `0x3641c0df` | 120,795 | 0 | 52.16 | 4,138 |
| `0x3641c0e0` | 120,795 | 0 | 51.66 | 4,599 |

Total: 362,385 calls with zero mismatches. Each run includes all 70,785 combinations of `start=-32..32`, `parent=0..32`, `child=0..32`; signed endpoint and invalid/overflow/null-sentinel cases; and 50,000 seeded full-width tuples. Mean cost was 0.215–0.223 us at 240 MHz. Maximum observations may include interrupts and are not WCET guarantees.

## Embedded use and conclusion

On-target results confirm floor behavior for negative odd residuals, safe signed endpoints, and transactionality when dimensions or final coordinate are invalid. It is useful for integer LCD/OLED/widget centering without a layout framework. It does not clip the child to the parent; a one-off local expression may be smaller. Candidate remains `SPECIALIZED` and isolated.
