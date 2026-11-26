#ifndef RM_FONT_PIXEL_SIZE_U32_H
#define RM_FONT_PIXEL_SIZE_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_font_pixel_size_u32(uint32_t size, uint32_t scale_q16,
                            uint32_t *pixels);
#endif
