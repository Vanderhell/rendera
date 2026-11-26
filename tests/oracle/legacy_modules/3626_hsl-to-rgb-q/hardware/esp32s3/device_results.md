# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; isolated candidate compiled, uploaded, and flash-verified by esptool.
- Arduino CLI reports 278,787 B program storage and 21,436 B global RAM.

## Differential runs

RGB output/status compared with an independent Python Fraction HSL inverse using `C=(1-|2L-1|)S`, `m=L-C/2`, six-sector interpolation, and nearest-even byte conversion.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3626c0de` | 443,225 | 0 | 210.00 | 4,839 |
| `0x3626c0df` | 443,225 | 0 | 210.01 | 4,808 |
| `0x3626c0e0` | 443,225 | 0 | 206.52 | 4,880 |

Total: 1,329,675 device calls, zero mismatches. Every run checks all 65,536 hue codes at six S/L boundary pairs (achromatic, black, white, full-saturation midpoint, and intermediate midpoint), primary/sector hues, invalid ranges and null-output sentinel preservation, plus 50,000 seeded random triples. This covers all hue codes at selected S/L values, not the full Cartesian domain. Mean cost was 0.861–0.875 us at 240 MHz. Maximum samples may include interrupts; they do not establish WCET.

## Embedded use and conclusion

The target confirms HSL lightness/chroma and sector interpolation at endpoints and across all hue codes. It is appropriate for deterministic embedded HSL controls, but code-domain HSL is not linear-light or perceptually uniform. A target LUT or direct RGB control may be preferable where this model is not required. Candidate remains `SPECIALIZED` and isolated.
