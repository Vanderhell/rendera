#ifndef RM_GLYPH_ROW_BYTES_U32_H
#define RM_GLYPH_ROW_BYTES_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_glyph_row_bytes_u32(uint32_t width, uint32_t bits_per_pixel,
                            uint32_t *bytes);
#endif
