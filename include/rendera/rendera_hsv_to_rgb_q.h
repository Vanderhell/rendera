#ifndef RENDERA_HSV_TO_RGB_Q_H
#define RENDERA_HSV_TO_RGB_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint32_t red, green, blue; } rendera_rgb_u8_t;
/* Hue is modulo-one-turn uint16; S,V are Q16.16 in [0,65536]. */
bool rendera_hsv_to_rgb_q(uint16_t hue_turns_q16, uint32_t saturation_q16,
                     uint32_t value_q16, rendera_rgb_u8_t *rgb);
#ifdef __cplusplus
}
#endif

#endif
