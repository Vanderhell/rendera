#ifndef RENDERA_TEXT_LINE_COUNT_U32_H
#define RENDERA_TEXT_LINE_COUNT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool rendera_text_line_count_u32(const uint32_t *advances, size_t count,
                            uint32_t max_width, uint32_t *lines);
#ifdef __cplusplus
}
#endif

#endif
