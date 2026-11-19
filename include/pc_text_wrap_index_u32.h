#ifndef RM_TEXT_WRAP_INDEX_U32_H
#define RM_TEXT_WRAP_INDEX_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_text_wrap_index_u32(const uint32_t *advances, size_t count,
                            uint32_t max_width, uint32_t line,
                            size_t *start_index);
#endif
