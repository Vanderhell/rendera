# ESP32-S3 device results

- Primitive: `rm_binary_run_vertical_u32` (SPECIALIZED), counts consecutive nonzero pixels down one column of a row-major byte image.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness uses a static 4096-byte image buffer; globals: 25,532 bytes; flash: 278,583 bytes.
- Three runs checked 779 calls each (2,337 total), with exact Python scan-oracle agreement. Coverage included tall/wide and 1×1 images, all-zero/all-nonzero and structured/random binary rows, varied x/start_y including start_y==height, x==width, start_y>height, zero dimensions, null pointers, and a width×height value overflowing uint32. Invalid calls preserved the output sentinel.
- Mean latency across the mixed corpus: 0.66913, 0.66384, and 0.66259 us/call. Maximum observed: 13,063 cycles (about 54.4 us at 240 MHz), for a long nonzero column. This is an observed maximum, not a WCET guarantee; runtime scales with run length and row stride.
- Compile, flash verification, and device comparisons passed. Caller must ensure the row-major image object really contains width×height bytes; the library API does not receive a buffer length.
- Useful for run-length segmentation of binary masks in row-major images when column-wise scans are required. Accesses are strided and can be cache-unfriendly on larger targets; a column-major representation or precomputed run table may be preferable for repeated column queries.
