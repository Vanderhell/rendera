# Rendera API reference

The installed headers are under `include/rendera/`. All operations return `true` on success and `false` for invalid pointers, invalid domains, or results that cannot be represented, except where an operation explicitly documents its own input model below. Unless stated otherwise, output parameters are written only after validation and calculation succeeds. Output pointers must designate distinct writable objects where an operation has multiple outputs.

## Animation

### `rendera_anim_ease_cubic_in_q`
Header `rendera/rendera_anim_ease_cubic_in_q.h`. Computes `round_even(p^3 / 2^32)` in unsigned Q16.16. `p` must be in `[0,65536]`; result is in the same range. Null output or out-of-range progress fails without writing the output.

### `rendera_anim_ease_cubic_inout_q`
Header `rendera/rendera_anim_ease_cubic_inout_q.h`. Symmetric cubic ease-in/out, with a single nearest-even rounding of the cubic segment. Input and result are unsigned Q16.16 in `[0,65536]`. Null output or input above 65536 fails without writing output.

### `rendera_anim_pingpong_progress_q`
Header `rendera/rendera_anim_pingpong_progress_q.h`. Produces a triangle wave over elapsed ticks; `duration_ticks` is the half-cycle and must be nonzero. Output is unsigned Q16.16 in `[0,65536]`. Integer interpolation uses nearest-even rounding. Null output or zero duration fails without writing output. Period arithmetic uses 64 bits, so `2*duration` is representable for every `uint32_t` duration.

## Raster and glyph metrics

### `rendera_binary_run_vertical_u32`
Header `rendera/rendera_binary_run_vertical_u32.h`. Counts consecutive nonzero bytes in a row-major image column beginning at `(x,start_y)`. Requires nonnull image/output, positive width/height, `x < width`, and `start_y <= height`; `start_y == height` succeeds with zero. Caller must provide at least `width*height` readable bytes and that extent must be representable as `size_t`. Invalid parameters fail without changing output.

### `rendera_glyph_row_bytes_u32`
Header `rendera/rendera_glyph_row_bytes_u32.h`. Returns `ceil(width*bits_per_pixel/8)`. Bits per pixel must be 1..32. Uses widened arithmetic; an unrepresentable `uint32_t` result or null output fails without a write. Zero width is valid and returns zero.

### `rendera_font_pixel_size_u32`
Header `rendera/rendera_font_pixel_size_u32.h`. Multiplies integer pixel size by an unsigned Q16.16 scale and rounds nearest-even. Any uint32 size and scale are accepted if the rounded result fits `uint32_t`; null output or overflow fails without a write.

## Color conversion

### `rendera_hsv_to_rgb_q`
Header `rendera/rendera_hsv_to_rgb_q.h`. Converts hue (`uint16_t`, modulo one turn) and saturation/value (unsigned Q16.16, each 0..65536) to RGB byte codes stored in `uint32_t` fields. Color channels use nearest-even rounding. Null output or either component above 65536 fails without modifying the structure.

### `rendera_hsl_to_rgb_q`
Header `rendera/rendera_hsl_to_rgb_q.h`. Converts modulo-turn `uint16_t` hue and unsigned Q16.16 saturation/lightness (0..65536) to RGB byte codes in `uint32_t` fields, with nearest-even channel rounding. Invalid components or null output fail without modifying the structure.

## Integer layout

### `rendera_layout_center_i32`
Header `rendera/rendera_layout_center_i32.h`. Centers a child extent in a nonnegative container extent, returning `container_start + floor((container_extent-child_extent)/2)`. Negative extents, null output, or an origin outside `int32_t` fail without a write. Child extent may exceed container extent.

### `rendera_layout_fit_aspect_i32`
Header `rendera/rendera_layout_fit_aspect_i32.h`. Fits positive source dimensions within positive box dimensions while preserving aspect ratio. It does not upscale when the source already fits. The constrained dimension equals the box dimension; the other uses integer truncation. Output dimensions must be distinct nonnull pointers. Invalid/nonpositive dimensions or a zero rounded-down dimension fail without writes.

### `rendera_layout_cover_aspect_i32`
Header `rendera/rendera_layout_cover_aspect_i32.h`. Computes dimensions preserving positive source aspect ratio while covering the box. The unconstrained dimension uses ceiling division. Invalid/nonpositive dimensions, null/equal outputs, or an output above `INT32_MAX` fail without writes.

### `rendera_layout_letterbox_i32`
Header `rendera/rendera_layout_letterbox_i32.h`. Fits positive source dimensions into the positive box while preserving aspect ratio. The limiting box dimension is filled; the other dimension is rounded down by integer division. Remaining pixels are centered with integer truncation (an odd spare pixel remains on the right/bottom). The operation may upscale. Null output, nonpositive dimensions, or a zero resulting dimension fails without writing the rectangle.

### `rendera_layout_margin_apply_i32`
Header `rendera/rendera_layout_margin_apply_i32.h`. Adds nonnegative margins to origin and subtracts them from extent. Inputs width/height and all margins must be nonnegative; output origin and extents must fit `int32_t` and remaining extents cannot be negative. Four nonnull, pairwise-distinct output pointers are required. Failure preserves outputs.

### `rendera_layout_padding_apply_i32`
Header `rendera/rendera_layout_padding_apply_i32.h`. Expands a rectangle outward by nonnegative padding: origin moves left/up and extent grows. Width/height and paddings must be nonnegative and every result must fit `int32_t`. Four nonnull, pairwise-distinct output pointers are required; failure preserves outputs.

## Text metrics

### `rendera_text_cursor_x_i32`
Header `rendera/rendera_text_cursor_x_i32.h`. Adds the first `cursor_index` signed advances to `origin_x`. Requires output, `cursor_index <= count`, and a nonnull advances array when count is nonzero. Result must fit `int32_t`; failure preserves output.

### `rendera_text_width_sum_i32`
Header `rendera/rendera_text_width_sum_i32.h`. Sums all signed advances in widened arithmetic and returns the nonnegative total as `uint32_t`. Null array is valid only when count is zero. Negative or greater-than-`UINT32_MAX` totals fail without writing output.

### `rendera_text_line_count_u32`
Header `rendera/rendera_text_line_count_u32.h`. Greedily groups unsigned advances into lines of `max_width`; an item is not split, and an item wider than the limit occupies its own line. Width must be nonzero. Empty input succeeds with zero lines. Null array is valid only for zero count. Failure (including a line count beyond `UINT32_MAX`) preserves output.

### `rendera_text_wrap_index_u32`
Header `rendera/rendera_text_wrap_index_u32.h`. Returns the first item index on the zero-based requested line under the same greedy, unsplit-item rule as line counting. Requires nonempty input, nonzero width, output and a nonnull array. Line zero starts at index zero; nonexistent lines fail without writing output.

## Notes

For pointer-based array operations, the caller owns storage and is responsible for valid object extents. These APIs do not allocate memory. No floating-point math library is required by the production library.
