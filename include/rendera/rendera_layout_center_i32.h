#ifndef RENDERA_LAYOUT_CENTER_I32_H
#define RENDERA_LAYOUT_CENTER_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Center a child extent in a container; odd residual space is biased right
 * (the returned child origin uses floor((container_extent-child_extent)/2)). */
bool rendera_layout_center_i32(int32_t container_start, int32_t container_extent,
                          int32_t child_extent, int32_t *child_start);
#ifdef __cplusplus
}
#endif

#endif
