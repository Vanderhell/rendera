#ifndef RENDERA_ANIM_EASE_CUBIC_INOUT_Q_H
#define RENDERA_ANIM_EASE_CUBIC_INOUT_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Symmetric single-round cubic ease-in-out in unsigned Q16.16 [0,65536].
 * False for out-of-domain input or null output; failure preserves output. */
bool rendera_anim_ease_cubic_inout_q(uint32_t progress_q16_16,
                                uint32_t *eased_q16_16);

#ifdef __cplusplus
}
#endif

#endif
