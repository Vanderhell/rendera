#ifndef RENDERA_TEST_SUPPORT_Q_MUL_ROUND_EVEN_H
#define RENDERA_TEST_SUPPORT_Q_MUL_ROUND_EVEN_H
#include <stdbool.h>
#include <stdint.h>
bool rendera_test_q_mul_round_even(int32_t a, int32_t b, unsigned fractional_bits,
                                  int32_t *product);
#endif
