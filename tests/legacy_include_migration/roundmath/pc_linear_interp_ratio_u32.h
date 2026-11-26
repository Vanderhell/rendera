#ifndef RM_LINEAR_INTERP_RATIO_U32_H
#define RM_LINEAR_INTERP_RATIO_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_linear_interp_ratio_u32(uint32_t a, uint32_t b, uint32_t numerator,
                                uint32_t denominator, uint32_t *result);
#endif
