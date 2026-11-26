#ifndef RENDERA_TEXT_WIDTH_SUM_I32_H
#define RENDERA_TEXT_WIDTH_SUM_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool rendera_text_width_sum_i32(const int32_t *advances, size_t count,
                           uint32_t *width);
#ifdef __cplusplus
}
#endif

#endif
