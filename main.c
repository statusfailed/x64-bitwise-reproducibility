#include <immintrin.h>
#include <stdint.h>
#include <stdio.h>

static inline unsigned bits_of_dpps(__m128 a, __m128 b) {
    __m128 r = _mm_dp_ps(a, b, 0xF1);
    return (unsigned)_mm_cvtsi128_si32(_mm_castps_si128(r));
}

static inline __m128 ps_from_u32x4(uint32_t x0, uint32_t x1, uint32_t x2, uint32_t x3) {
    __m128i i = _mm_setr_epi32((int)x0, (int)x1, (int)x2, (int)x3);
    return _mm_castsi128_ps(i);
}

int main(void) {
    __m128 a = ps_from_u32x4(0x7FC01234u, 0x7FA00001u, 0xFFC0DEADu, 0x3F800000u);
    __m128 b = ps_from_u32x4(0x7FC0BEEFu, 0xFFA00002u, 0x7FC00000u, 0x40000000u);
    unsigned out = bits_of_dpps(a, b);
    printf("bits_of_dpps(a, b) = 0x%08x\n", out);
    return 0;
}
