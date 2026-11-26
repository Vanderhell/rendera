#ifndef RENDERA_BINARY_RUN_VERTICAL_U32_H
#define RENDERA_BINARY_RUN_VERTICAL_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Row-major byte image; count nonzero cells down column x from start_y.
 * start_y==height returns zero; invalid args preserve *run_length. */
bool rendera_binary_run_vertical_u32(const uint8_t *image, uint32_t width,
                                uint32_t height, uint32_t x,
                                uint32_t start_y, uint32_t *run_length);
#ifdef __cplusplus
}
#endif

#endif
