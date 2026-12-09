# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 7/7 passed.
- Validation application image: 189,792 bytes, including ESP-IDF runtime and validation harness; this is not isolated Rendera library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **3399 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `18` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `rendera_anim_ease_cubic_in_q` | 231081 | 53 | 36 | 1520 |
| `rendera_anim_ease_cubic_inout_q` | 231077 | 64 | 39 | 1526 |
| `rendera_anim_pingpong_progress_q` | 233160 | 472 | 42 | 1967 |
| `rendera_binary_run_vertical_u32` | 17448 | 78 | 47 | 1647 |
| `rendera_font_pixel_size_u32` | 2 | 325 | 52 | 599 |
| `rendera_glyph_row_bytes_u32` | 100003 | 58 | 44 | 1431 |
| `rendera_hsl_to_rgb_q` | 2 | 2716 | 44 | 5388 |
| `rendera_hsv_to_rgb_q` | 3 | 2114 | 43 | 5317 |
| `rendera_layout_center_i32` | 2 | 544 | 42 | 1046 |
| `rendera_layout_cover_aspect_i32` | 1 | 2978 | 2978 | 2978 |
| `rendera_layout_fit_aspect_i32` | 1 | 1795 | 1795 | 1795 |
| `rendera_layout_letterbox_i32` | 1 | 1891 | 1891 | 1891 |
| `rendera_layout_margin_apply_i32` | 2 | 1629 | 148 | 3110 |
| `rendera_layout_padding_apply_i32` | 2 | 1545 | 113 | 2977 |
| `rendera_text_cursor_x_i32` | 2 | 585 | 47 | 1123 |
| `rendera_text_line_count_u32` | 2 | 487 | 48 | 927 |
| `rendera_text_width_sum_i32` | 3 | 315 | 41 | 842 |
| `rendera_text_wrap_index_u32` | 2 | 790 | 154 | 1427 |
