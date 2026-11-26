#ifndef RENDERA_ANIM_EASE_CUBIC_IN_Q_H
#define RENDERA_ANIM_EASE_CUBIC_IN_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact normalized unsigned Q16.16 cubic ease-in: round-even(p^3/2^32).
 * Valid p is 0..65536. False for out-of-range input or null output;
 * failure preserves *eased_q16_16. */
bool rendera_anim_ease_cubic_in_q(uint32_t progress_q16_16,
                             uint32_t *eased_q16_16);

#ifdef __cplusplus
}
#endif

#endif
