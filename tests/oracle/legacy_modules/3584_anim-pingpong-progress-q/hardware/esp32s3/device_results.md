# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; firmware compiles the candidate plus its production `rm_linear_interp_ratio_u32` dependency.
- Arduino CLI reports 278,639 B program storage and 21,436 B global RAM; upload completed and esptool verified the image.

## Differential runs

Output/status compared with an independent Python Fraction implementation of modulo phase, triangle-wave fold, and nearest-even Q16.16 scaling.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3584c0de` | 53,202 | 0 | 363.88 | 6,549 |
| `0x3584c0df` | 53,202 | 0 | 360.91 | 6,548 |
| `0x3584c0e0` | 53,202 | 0 | 363.22 | 7,676 |

Total: 159,606 device calls, no mismatches. Every run checks all 33,152 elapsed values in `0..4d` for durations 1–128, endpoint/period boundary values including UINT32_MAX duration and elapsed, zero-duration and null-output sentinel behavior, plus 20,000 seeded full-width cases. Mean runtime was 1.50–1.52 us at 240 MHz. Maximum cycle samples may include interrupts; they do not establish a hard WCET. The primitive is stateless, so long-run drift testing does not apply.

## Embedded use and conclusion

On-target output follows the triangle-wave contract through both reversals, maximum-period arithmetic, and quantization boundaries. Cost is about 1.5 us per call on this board. For high-rate animation or control loops, a phase accumulator may be cheaper than modulo/division. Candidate remains `SPECIALIZED` for LED/UI progress indications and is not added to the public production API.
