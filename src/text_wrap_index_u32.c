#include "rendera/rendera_text_wrap_index_u32.h"
#include <stddef.h>

bool rendera_text_wrap_index_u32(const uint32_t *advances, size_t count,
                            uint32_t max_width, uint32_t line,
                            size_t *start_index)
{
    size_t i;
    uint32_t current = 0u;
    uint64_t used = 0u;
    if (start_index == NULL || (advances == NULL && count != 0u) || max_width == 0u || count == 0u) return false;
    if (line == 0u) { *start_index = 0u; return true; }
    for (i = 0u; i < count; ++i) {
        if (i != 0u && used != 0u && used + advances[i] > max_width) {
            if (current == UINT32_MAX) return false;
            ++current;
            if (current == line) { *start_index = i; return true; }
            used = advances[i];
        } else {
            used += advances[i];
        }
    }
    return false;
}
