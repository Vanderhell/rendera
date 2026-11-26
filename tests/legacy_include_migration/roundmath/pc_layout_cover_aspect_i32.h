#ifndef RM_LAYOUT_COVER_ASPECT_I32_H
#define RM_LAYOUT_COVER_ASPECT_I32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_layout_cover_aspect_i32(int32_t source_width,int32_t source_height,
                                int32_t box_width,int32_t box_height,
                                int32_t *out_width,int32_t *out_height);
#endif
