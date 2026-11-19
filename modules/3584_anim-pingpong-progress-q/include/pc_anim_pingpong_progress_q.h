#ifndef RM_ANIM_PINGPONG_PROGRESS_Q_H
#define RM_ANIM_PINGPONG_PROGRESS_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Triangle-wave progress in unsigned Q16.16 [0,65536]. duration is one
 * endpoint-to-endpoint half-cycle. False for zero duration/null output;
 * failure preserves *progress_q16_16. */
bool pc_anim_pingpong_progress_q(uint32_t elapsed_ticks,
                                 uint32_t duration_ticks,
                                 uint32_t *progress_q16_16);

#endif
