#include "rendera/rendera_text_width_sum_i32.h"
#include <stddef.h>

bool rendera_text_width_sum_i32(const int32_t *advances, size_t count,
                           uint32_t *width)
{
    size_t i;
    int64_t total = 0;
    if (width == NULL || (advances == NULL && count != 0u)) return false;
#if SIZE_MAX > UINT32_MAX
    if (count > (size_t)UINT32_MAX) return false;
#endif
    for (i = 0u; i < count; ++i) {
        total += (int64_t)advances[i];
    }
    if (total < 0 || (uint64_t)total > UINT32_MAX) return false;
    *width = (uint32_t)total;
    return true;
}
