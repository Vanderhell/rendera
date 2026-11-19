#ifndef RM_HSL_TO_RGB_Q_H
#define RM_HSL_TO_RGB_Q_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t red, green, blue; } pc_hsl_rgb_u8_t;
bool pc_hsl_to_rgb_q(uint16_t hue_turns_q16, uint32_t saturation_q16,
                     uint32_t lightness_q16, pc_hsl_rgb_u8_t *rgb);
#endif
