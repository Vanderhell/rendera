#ifndef RENDERA_HSL_TO_RGB_Q_H
#define RENDERA_HSL_TO_RGB_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t red, green, blue; } rendera_hsl_rgb_u8_t;
bool rendera_hsl_to_rgb_q(uint16_t hue_turns_q16, uint32_t saturation_q16,
                     uint32_t lightness_q16, rendera_hsl_rgb_u8_t *rgb);
#ifdef __cplusplus
}
#endif

#endif
