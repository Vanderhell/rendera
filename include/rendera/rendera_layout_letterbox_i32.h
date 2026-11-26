#ifndef RENDERA_LAYOUT_LETTERBOX_I32_H
#define RENDERA_LAYOUT_LETTERBOX_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct { int32_t left,top,width,height; } rendera_layout_rect_i32_t;
bool rendera_layout_letterbox_i32(int32_t source_width,int32_t source_height,
                             int32_t box_width,int32_t box_height,
                             rendera_layout_rect_i32_t *viewport);
#ifdef __cplusplus
}
#endif

#endif
