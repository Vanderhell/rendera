# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; candidate C implementation compiled, uploaded, and flash-verified.
- Arduino CLI reports 278,723 B program storage and 21,436 B global RAM.

## Differential runs

Output RGB and status were compared against an independent exact Fraction HSV inverse: sector selection, chroma, triangular interpolation, offset, then nearest-even conversion to RGB byte codes.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3624c0de` | 377,688 | 0 | 172.30 | 4,784 |
| `0x3624c0df` | 377,688 | 0 | 172.22 | 4,809 |
| `0x3624c0e0` | 377,688 | 0 | 170.22 | 4,812 |

Total: 1,133,064 device calls and zero mismatches. Each run covers every uint16 hue with five S/V edge pairs (0/0, 0/1, half saturation/full value, near-full saturation/half value, full/full), canonical hues, invalid S/V and null-output sentinel behavior, plus 50,000 seeded random HSV triples. This is full hue coverage at selected S/V values, not exhaustive Cartesian S/V coverage. Mean cost was 0.709–0.718 us at 240 MHz. Maximum samples may include interrupts and are not WCET bounds.

## Embedded use and conclusion

On-target evidence confirms sector boundaries, hue wrapping, saturation/value endpoints, exact channel rounding and transactional errors. It is useful for firmware LED/color controls that accept HSV. It is code-domain conversion rather than linear-light or perceptual color processing; a lookup table or float path may suit other targets better. Candidate remains `SPECIALIZED` and isolated.
