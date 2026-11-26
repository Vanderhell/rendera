#ifndef RM_LAYOUT_PADDING_APPLY_I32_H
#define RM_LAYOUT_PADDING_APPLY_I32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_layout_padding_apply_i32(int32_t x, int32_t y, int32_t width,
                                 int32_t height, int32_t left, int32_t top,
                                 int32_t right, int32_t bottom,
                                 int32_t *out_x, int32_t *out_y,
                                 int32_t *out_width, int32_t *out_height);
#endif
