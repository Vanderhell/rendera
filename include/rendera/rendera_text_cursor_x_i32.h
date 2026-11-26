#ifndef RENDERA_TEXT_CURSOR_X_I32_H
#define RENDERA_TEXT_CURSOR_X_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool rendera_text_cursor_x_i32(int32_t origin_x, const int32_t *advances,
                          size_t count, size_t cursor_index, int32_t *x);
#ifdef __cplusplus
}
#endif

#endif
