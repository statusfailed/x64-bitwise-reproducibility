#include <immintrin.h>
#include <stdint.h>
#include <stdio.h>

static inline unsigned bits_of_vdpps(__m256 a, __m256 b) {
    __m256 r = _mm256_dp_ps(a, b, 0xF1);
    return (unsigned)_mm_cvtsi128_si32(_mm_castps_si128(_mm256_castps256_ps128(r)));
}

static inline __m256 ps_from_u32x8(uint32_t x0, uint32_t x1, uint32_t x2, uint32_t x3,
                                   uint32_t x4, uint32_t x5, uint32_t x6, uint32_t x7) {
    __m256i i = _mm256_setr_epi32((int)x0, (int)x1, (int)x2, (int)x3,
                                  (int)x4, (int)x5, (int)x6, (int)x7);
    return _mm256_castsi256_ps(i);
}

int main(void) {
    __m256 a = ps_from_u32x8(
        0x7FC01234u, 0x7FA00001u, 0xFFC0DEADu, 0x3F800000u,
        0x7FC05678u, 0x7FA00003u, 0xFFC0C0DEu, 0x40400000u
    );
    __m256 b = ps_from_u32x8(
        0x7FC0BEEFu, 0xFFA00002u, 0x7FC00000u, 0x40000000u,
        0x7FC0FACEu, 0xFFA00004u, 0x7FC00001u, 0x40800000u
    );
    unsigned out = bits_of_vdpps(a, b);
    printf("bits_of_vdpps(a, b) = 0x%08x\n", out);
    return 0;
}
