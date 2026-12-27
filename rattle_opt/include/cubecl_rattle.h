/* SPDX-License-Identifier: MIT */
#ifndef CUBECL_RATTLE_H
#define CUBECL_RATTLE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert raw MXFP4 E2M1 bits (low nibble of fp4_bits) to IEEE-754 double.
 * No preconditions: defined for all 256 uint8_t values, preserving -0.0
 * (0x8000000000000000ULL) for low nibble 0x8. */
double cubecl_rattle_fp4_to_f64_base(uint8_t fp4_bits);
double cubecl_rattle_fp4_to_f64_opt(uint8_t fp4_bits);

#ifdef __cplusplus
}
#endif

#endif /* CUBECL_RATTLE_H */
