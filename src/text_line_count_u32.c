#include "rendera/rendera_text_line_count_u32.h"
#include <stddef.h>

bool rendera_text_line_count_u32(const uint32_t *advances, size_t count,
                            uint32_t max_width, uint32_t *lines)
{
    size_t i;
    uint32_t nlines = 0u;
    uint64_t used = 0u;
    if (lines == NULL || (advances == NULL && count != 0u) || max_width == 0u) return false;
    if (count == 0u) { *lines = 0u; return true; }
    nlines = 1u;
    for (i = 0u; i < count; ++i) {
        if (used != 0u && used + advances[i] > max_width) {
            if (nlines == UINT32_MAX) return false;
            ++nlines;
            used = advances[i];
        } else {
            used += advances[i];
        }
    }
    *lines = nlines;
    return true;
}
