#ifndef RENDERA_GLYPH_ROW_BYTES_U32_H
#define RENDERA_GLYPH_ROW_BYTES_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool rendera_glyph_row_bytes_u32(uint32_t width, uint32_t bits_per_pixel,
                            uint32_t *bytes);
#ifdef __cplusplus
}
#endif

#endif
