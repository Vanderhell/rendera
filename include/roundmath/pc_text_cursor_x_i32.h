#ifndef RM_TEXT_CURSOR_X_I32_H
#define RM_TEXT_CURSOR_X_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_text_cursor_x_i32(int32_t origin_x, const int32_t *advances,
                          size_t count, size_t cursor_index, int32_t *x);
#endif
