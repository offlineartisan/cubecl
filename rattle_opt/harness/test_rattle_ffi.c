/* SPDX-License-Identifier: MIT */
#include "cubecl_rattle.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t f64_to_bits(double x) {
    uint64_t b;
    memcpy(&b, &x, sizeof(b));
    return b;
}

static const uint64_t EXPECTED_E2M1_BITS[16] = {
    0x0000000000000000ULL, /*  0.0 */
    0x3FE0000000000000ULL, /*  0.5 */
    0x3FF0000000000000ULL, /*  1.0 */
    0x3FF8000000000000ULL, /*  1.5 */
    0x4000000000000000ULL, /*  2.0 */
    0x4008000000000000ULL, /*  3.0 */
    0x4010000000000000ULL, /*  4.0 */
    0x4018000000000000ULL, /*  6.0 */
    0x8000000000000000ULL, /* -0.0 */
    0xBFE0000000000000ULL, /* -0.5 */
    0xBFF0000000000000ULL, /* -1.0 */
    0xBFF8000000000000ULL, /* -1.5 */
    0x4000000000000000ULL | (1ULL << 63), /* -2.0 */
    0x4008000000000000ULL | (1ULL << 63), /* -3.0 */
    0x4010000000000000ULL | (1ULL << 63), /* -4.0 */
    0x4018000000000000ULL | (1ULL << 63), /* -6.0 */
};

int main(void) {
    for (unsigned code = 0; code < 256; ++code) {
        uint8_t b = (uint8_t)code;
        uint64_t exp = EXPECTED_E2M1_BITS[code & 0x0FU];
        uint64_t got_base = f64_to_bits(cubecl_rattle_fp4_to_f64_base(b));
        uint64_t got_opt = f64_to_bits(cubecl_rattle_fp4_to_f64_opt(b));
        if (got_base != exp || got_opt != exp) {
            fprintf(stderr, "MISMATCH code=0x%02x exp=0x%016llx base=0x%016llx opt=0x%016llx\n",
                    code,
                    (unsigned long long)exp,
                    (unsigned long long)got_base,
                    (unsigned long long)got_opt);
            return 1;
        }
    }
    printf("FFI parity OK: all 256 uint8_t inputs match base, opt, and expected IEEE-754 bits (including -0.0).\n");
    return 0;
}
