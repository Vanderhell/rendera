#ifndef RENDERA_INTERNAL_LINEAR_INTERP_RATIO_U32_H
#define RENDERA_INTERNAL_LINEAR_INTERP_RATIO_U32_H

#include <stdbool.h>
#include <stdint.h>

static inline bool rendera_internal_linear_interp_ratio_u32(
    uint32_t a, uint32_t b, uint32_t numerator, uint32_t denominator,
    uint32_t *result)
{
    uint64_t magnitude, product, quotient, remainder, base;
    int increasing;

    if (result == 0 || denominator == 0u || numerator > denominator) {
        return false;
    }
    increasing = b >= a;
    magnitude = increasing ? (uint64_t)b - a : (uint64_t)a - b;
    product = magnitude * numerator;
    quotient = product / denominator;
    remainder = product % denominator;
    base = increasing ? (uint64_t)a + quotient : (uint64_t)a - quotient;
    if (remainder > (uint64_t)denominator - remainder ||
        (remainder == (uint64_t)denominator - remainder && (base & 1u) != 0u)) {
        base = increasing ? base + 1u : base - 1u;
    }
    *result = (uint32_t)base;
    return true;
}

#endif
