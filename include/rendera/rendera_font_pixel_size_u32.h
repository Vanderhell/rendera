#ifndef RENDERA_FONT_PIXEL_SIZE_U32_H
#define RENDERA_FONT_PIXEL_SIZE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool rendera_font_pixel_size_u32(uint32_t size, uint32_t scale_q16,
                            uint32_t *pixels);
#ifdef __cplusplus
}
#endif

#endif
