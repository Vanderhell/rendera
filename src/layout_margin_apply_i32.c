#include "rendera/rendera_layout_margin_apply_i32.h"
#include <limits.h>
#include <stddef.h>

bool rendera_layout_margin_apply_i32(int32_t x, int32_t y, int32_t width,
                                int32_t height, int32_t left, int32_t top,
                                int32_t right, int32_t bottom,
                                int32_t *out_x, int32_t *out_y,
                                int32_t *out_width, int32_t *out_height)
{
    int64_t nx, ny, nw, nh;
    if (out_x == NULL || out_y == NULL || out_width == NULL || out_height == NULL ||
        out_x == out_y || out_x == out_width || out_x == out_height ||
        out_y == out_width || out_y == out_height || out_width == out_height ||
        width < 0 || height < 0 || left < 0 || top < 0 || right < 0 || bottom < 0) {
        return false;
    }
    nx = (int64_t)x + left;
    ny = (int64_t)y + top;
    nw = (int64_t)width - left - right;
    nh = (int64_t)height - top - bottom;
    if (nx < INT32_MIN || nx > INT32_MAX || ny < INT32_MIN || ny > INT32_MAX ||
        nw < 0 || nw > INT32_MAX || nh < 0 || nh > INT32_MAX) {
        return false;
    }
    *out_x = (int32_t)nx;
    *out_y = (int32_t)ny;
    *out_width = (int32_t)nw;
    *out_height = (int32_t)nh;
    return true;
}
