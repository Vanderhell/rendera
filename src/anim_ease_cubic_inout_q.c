#include "rendera/rendera_anim_ease_cubic_inout_q.h"

#include <stddef.h>

bool rendera_anim_ease_cubic_inout_q(uint32_t progress_q16_16,
                                uint32_t *eased_q16_16)
{
    uint32_t t;
    uint64_t numerator, quotient, remainder;
    const bool descending = progress_q16_16 >= 32768u;
    if (eased_q16_16 == NULL || progress_q16_16 > 65536u) return false;
    t = descending ? 65536u - progress_q16_16 : progress_q16_16;
    numerator = (uint64_t)t * t * t;
    quotient = numerator >> 30;
    remainder = numerator & UINT64_C(0x3FFFFFFF);
    if (remainder > UINT64_C(0x20000000) ||
        (remainder == UINT64_C(0x20000000) && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    *eased_q16_16 = descending ? 65536u - (uint32_t)quotient : (uint32_t)quotient;
    return true;
}
