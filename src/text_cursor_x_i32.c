#include "rendera/rendera_text_cursor_x_i32.h"
#include <limits.h>
#include <stddef.h>

bool rendera_text_cursor_x_i32(int32_t origin_x, const int32_t *advances,
                          size_t count, size_t cursor_index, int32_t *x)
{
    size_t i;
    int64_t sum = origin_x;
    if (x == NULL || (advances == NULL && count != 0u) || cursor_index > count) return false;
#if SIZE_MAX > UINT32_MAX
    if (count > (size_t)UINT32_MAX) return false;
#endif
    for (i = 0u; i < cursor_index; ++i) sum += advances[i];
    if (sum < INT32_MIN || sum > INT32_MAX) return false;
    *x = (int32_t)sum;
    return true;
}
