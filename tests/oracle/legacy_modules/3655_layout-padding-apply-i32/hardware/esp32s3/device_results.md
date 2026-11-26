# ESP32-S3 device validation — rm_layout_padding_apply_i32

Board: ESP32-S3 v0.2, 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated candidate was compiled and uploaded. Arduino reports 278,927 bytes program storage and 21,436 bytes global/static RAM (uploaded binary 279,072 bytes). The harness measures call cycles and starts all outputs with distinct sentinels to verify transactional rejection for invalid inputs, null pointers, and every pairwise alias.

## Differential test

Three runs were compared with an independent Python arbitrary-precision reference. Each run covers 59,049 combinations (origins -2/0/2, dimensions 0..8, each padding 0..2), 12 directed int32 edge and invalid cases, ten null/alias arrangements, and 25,000 seeded full-int32 tuples. The oracle checks all four output bounds after exact arithmetic.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| 0x3655c0de | 84,071 | 0 | 137.16 | 3,720 |
| 0x3655c0df | 84,071 | 0 | 133.10 | 4,721 |
| 0x3655c0e0 | 84,071 | 0 | 132.36 | 3,724 |
| Total | 252,213 | 0 | — | 4,721 |

Mean latency was 0.552–0.572 microseconds at 240 MHz. Maximum observed is not a WCET guarantee. All success values and rejection sentinels matched.

## Embedded use

Useful for deriving checked outer bounds around display content, labels, or panels when padding must be nonnegative and overflow must fail explicitly. It has no heap, lookup table, or persistent state; fixed additions/subtractions and checks dominate its small cost. For one-off geometry, inline checked arithmetic may be smaller. It does not clip to parent bounds or validate the original rectangle's far edge.
