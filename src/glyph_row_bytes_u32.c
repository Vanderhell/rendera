#include "rendera/rendera_glyph_row_bytes_u32.h"
#include <stddef.h>

bool rendera_glyph_row_bytes_u32(uint32_t width, uint32_t bits_per_pixel,
                            uint32_t *bytes)
{
    uint64_t bits, result;
    if (bytes == NULL || bits_per_pixel == 0u || bits_per_pixel > 32u) return false;
    bits = (uint64_t)width * bits_per_pixel;
    result = bits / 8u + ((bits % 8u) != 0u ? UINT64_C(1) : UINT64_C(0));
    if (result > UINT32_MAX) return false;
    *bytes = (uint32_t)result;
    return true;
}
