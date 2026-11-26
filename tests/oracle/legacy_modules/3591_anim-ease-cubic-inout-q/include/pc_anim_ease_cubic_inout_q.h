#ifndef RM_ANIM_EASE_CUBIC_INOUT_Q_H
#define RM_ANIM_EASE_CUBIC_INOUT_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Symmetric single-round cubic ease-in-out in unsigned Q16.16 [0,65536].
 * False for out-of-domain input or null output; failure preserves output. */
bool pc_anim_ease_cubic_inout_q(uint32_t progress_q16_16,
                                uint32_t *eased_q16_16);

#endif
