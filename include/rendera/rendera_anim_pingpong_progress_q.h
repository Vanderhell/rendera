#ifndef RENDERA_ANIM_PINGPONG_PROGRESS_Q_H
#define RENDERA_ANIM_PINGPONG_PROGRESS_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Triangle-wave progress in unsigned Q16.16 [0,65536]. duration is one
 * endpoint-to-endpoint half-cycle. False for zero duration/null output;
 * failure preserves *progress_q16_16. */
bool rendera_anim_pingpong_progress_q(uint32_t elapsed_ticks,
                                 uint32_t duration_ticks,
                                 uint32_t *progress_q16_16);

#ifdef __cplusplus
}
#endif

#endif
