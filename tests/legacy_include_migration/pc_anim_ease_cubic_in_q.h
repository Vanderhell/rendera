#ifndef RM_ANIM_EASE_CUBIC_IN_Q_H
#define RM_ANIM_EASE_CUBIC_IN_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Exact normalized unsigned Q16.16 cubic ease-in: round-even(p^3/2^32).
 * Valid p is 0..65536. False for out-of-range input or null output;
 * failure preserves *eased_q16_16. */
bool pc_anim_ease_cubic_in_q(uint32_t progress_q16_16,
                             uint32_t *eased_q16_16);

#endif
