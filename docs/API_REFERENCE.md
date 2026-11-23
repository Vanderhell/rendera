# Rendera API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **20**. Candidate source packages assigned: **18**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_anim_ease_cubic_in_q`

- Header: `include/pc_anim_ease_cubic_in_q.h`
- Declaration: `bool pc_anim_ease_cubic_in_q(uint32_t progress_q16_16, uint32_t *eased_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3589_anim-ease-cubic-in-q_pc_anim_ease_cubic_in_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_anim_ease_cubic_inout_q`

- Header: `include/pc_anim_ease_cubic_inout_q.h`
- Declaration: `bool pc_anim_ease_cubic_inout_q(uint32_t progress_q16_16, uint32_t *eased_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3591_anim-ease-cubic-inout-q_pc_anim_ease_cubic_inout_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_anim_pingpong_progress_q`

- Header: `include/pc_anim_pingpong_progress_q.h`
- Declaration: `bool pc_anim_pingpong_progress_q(uint32_t elapsed_ticks, uint32_t duration_ticks, uint32_t *progress_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3584_anim-pingpong-progress-q_pc_anim_pingpong_progress_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_binary_run_vertical_u32`

- Header: `include/pc_binary_run_vertical_u32.h`
- Declaration: `bool pc_binary_run_vertical_u32(const uint8_t *image, uint32_t width, uint32_t height, uint32_t x, uint32_t start_y, uint32_t *run_length);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3512_binary-run-vertical-u32_pc_binary_run_vertical_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_font_pixel_size_u32`

- Header: `include/pc_font_pixel_size_u32.h`
- Declaration: `bool pc_font_pixel_size_u32(uint32_t size, uint32_t scale_q16, uint32_t *pixels);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3680_font-pixel-size-u32_pc_font_pixel_size_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_glyph_row_bytes_u32`

- Header: `include/pc_glyph_row_bytes_u32.h`
- Declaration: `bool pc_glyph_row_bytes_u32(uint32_t width, uint32_t bits_per_pixel, uint32_t *bytes);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3661_glyph-row-bytes-u32_pc_glyph_row_bytes_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hsl_to_rgb_q`

- Header: `include/pc_hsl_to_rgb_q.h`
- Declaration: `bool pc_hsl_to_rgb_q(uint16_t hue_turns_q16, uint32_t saturation_q16, uint32_t lightness_q16, pc_hsl_rgb_u8_t *rgb);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3626_hsl-to-rgb-q_pc_hsl_to_rgb_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hsv_to_rgb_q`

- Header: `include/pc_hsv_to_rgb_q.h`
- Declaration: `bool pc_hsv_to_rgb_q(uint16_t hue_turns_q16, uint32_t saturation_q16, uint32_t value_q16, pc_rgb_u8_t *rgb);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3624_hsv-to-rgb-q_pc_hsv_to_rgb_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_center_i32`

- Header: `include/pc_layout_center_i32.h`
- Declaration: `bool pc_layout_center_i32(int32_t container_start, int32_t container_extent, int32_t child_extent, int32_t *child_start);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3641_layout-center-i32_pc_layout_center_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_cover_aspect_i32`

- Header: `include/pc_layout_cover_aspect_i32.h`
- Declaration: `bool pc_layout_cover_aspect_i32(int32_t source_width,int32_t source_height, int32_t box_width,int32_t box_height, int32_t *out_width,int32_t *out_height);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3649_layout-cover-aspect-i32_pc_layout_cover_aspect_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_fit_aspect_i32`

- Header: `include/pc_layout_fit_aspect_i32.h`
- Declaration: `bool pc_layout_fit_aspect_i32(int32_t source_width,int32_t source_height, int32_t box_width,int32_t box_height, int32_t *out_width,int32_t *out_height);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3648_layout-fit-aspect-i32_pc_layout_fit_aspect_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_letterbox_i32`

- Header: `include/pc_layout_letterbox_i32.h`
- Declaration: `bool pc_layout_letterbox_i32(int32_t source_width,int32_t source_height, int32_t box_width,int32_t box_height, pc_layout_rect_i32_t *viewport);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3650_layout-letterbox-i32_pc_layout_letterbox_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_margin_apply_i32`

- Header: `include/pc_layout_margin_apply_i32.h`
- Declaration: `bool pc_layout_margin_apply_i32(int32_t x, int32_t y, int32_t width, int32_t height, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t *out_x, int32_t *out_y, int32_t *out_width, int32_t *out_height);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3654_layout-margin-apply-i32_pc_layout_margin_apply_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_layout_padding_apply_i32`

- Header: `include/pc_layout_padding_apply_i32.h`
- Declaration: `bool pc_layout_padding_apply_i32(int32_t x, int32_t y, int32_t width, int32_t height, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t *out_x, int32_t *out_y, int32_t *out_width, int32_t *out_height);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3655_layout-padding-apply-i32_pc_layout_padding_apply_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_linear_interp_ratio_u32`

- Header: `include/roundmath/pc_linear_interp_ratio_u32.h`
- Declaration: `bool pc_linear_interp_ratio_u32(uint32_t a, uint32_t b, uint32_t numerator, uint32_t denominator, uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_linear_interp_ratio_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_mul_round_even`

- Header: `include/roundmath/q_mul_round_even.h`
- Declaration: `bool pc_q_mul_round_even(int32_t a,int32_t b,unsigned fractional_bits,int32_t *product);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_mul_round_even.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_text_cursor_x_i32`

- Header: `include/pc_text_cursor_x_i32.h`
- Declaration: `bool pc_text_cursor_x_i32(int32_t origin_x, const int32_t *advances, size_t count, size_t cursor_index, int32_t *x);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3675_text-cursor-x-i32_pc_text_cursor_x_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_text_line_count_u32`

- Header: `include/pc_text_line_count_u32.h`
- Declaration: `bool pc_text_line_count_u32(const uint32_t *advances, size_t count, uint32_t max_width, uint32_t *lines);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3668_text-line-count-u32_pc_text_line_count_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_text_width_sum_i32`

- Header: `include/pc_text_width_sum_i32.h`
- Declaration: `bool pc_text_width_sum_i32(const int32_t *advances, size_t count, uint32_t *width);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3666_text-width-sum-i32_pc_text_width_sum_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_text_wrap_index_u32`

- Header: `include/pc_text_wrap_index_u32.h`
- Declaration: `bool pc_text_wrap_index_u32(const uint32_t *advances, size_t count, uint32_t max_width, uint32_t line, size_t *start_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3669_text-wrap-index-u32_pc_text_wrap_index_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.
