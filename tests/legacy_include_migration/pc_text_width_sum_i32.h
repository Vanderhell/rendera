#ifndef RM_TEXT_WIDTH_SUM_I32_H
#define RM_TEXT_WIDTH_SUM_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_text_width_sum_i32(const int32_t *advances, size_t count,
                           uint32_t *width);
#endif
