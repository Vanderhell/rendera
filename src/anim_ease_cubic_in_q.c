#include "rendera/rendera_anim_ease_cubic_in_q.h"

#include <stddef.h>

bool rendera_anim_ease_cubic_in_q(uint32_t progress_q16_16,
                             uint32_t *eased_q16_16)
{
    uint64_t numerator, quotient, remainder;
    if (eased_q16_16 == NULL || progress_q16_16 > 65536u) return false;
    numerator = (uint64_t)progress_q16_16 * progress_q16_16 * progress_q16_16;
    quotient = numerator >> 32;
    remainder = numerator & UINT64_C(0xFFFFFFFF);
    if (remainder > UINT64_C(0x80000000) ||
        (remainder == UINT64_C(0x80000000) && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    *eased_q16_16 = (uint32_t)quotient;
    return true;
}
