#include "rendera/rendera_font_pixel_size_u32.h"
#include <stddef.h>

bool rendera_font_pixel_size_u32(uint32_t size, uint32_t scale_q16,
                            uint32_t *pixels)
{
    uint64_t product, quotient, remainder;
    if (pixels == NULL) return false;
    product = (uint64_t)size * scale_q16;
    quotient = product >> 16;
    remainder = product & UINT64_C(0xffff);
    if (remainder > UINT64_C(0x8000) ||
        (remainder == UINT64_C(0x8000) && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    if (quotient > UINT32_MAX) return false;
    *pixels = (uint32_t)quotient;
    return true;
}
