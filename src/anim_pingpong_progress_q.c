#include "rendera/rendera_anim_pingpong_progress_q.h"

#include "internal/linear_interp_ratio_u32.h"

#include <stddef.h>

bool rendera_anim_pingpong_progress_q(uint32_t elapsed_ticks,
                                 uint32_t duration_ticks,
                                 uint32_t *progress_q16_16)
{
    uint64_t period, phase;
    uint32_t folded;
    if (progress_q16_16 == NULL || duration_ticks == 0u) return false;
    period = (uint64_t)duration_ticks * UINT64_C(2);
    phase = (uint64_t)elapsed_ticks % period;
    folded = phase <= duration_ticks ? (uint32_t)phase
                                     : (uint32_t)(period - phase);
    return rendera_internal_linear_interp_ratio_u32(0u, 65536u, folded, duration_ticks,
                                      progress_q16_16);
}
