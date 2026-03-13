#include <immintrin.h>
#include <stdint.h>

static inline unsigned bits_of_dpps(__m128 a, __m128 b) {
    __m128 r = _mm_dp_ps(a, b, 0xF1);   // all 4 products participate, result in lane 0
    return (unsigned)_mm_cvtsi128_si32(_mm_castps_si128(r));
}

static inline __m128 ps_from_u32x4(uint32_t x0, uint32_t x1, uint32_t x2, uint32_t x3) {
    __m128i i = _mm_setr_epi32((int)x0, (int)x1, (int)x2, (int)x3);
    return _mm_castsi128_ps(i);
}

static inline long sys_write(unsigned long fd, const void *buf, unsigned long len) {
    long ret;
    __asm__ volatile(
        "syscall"
        : "=a"(ret)
        : "a"(1UL), "D"(fd), "S"(buf), "d"(len)
        : "rcx", "r11", "memory"
    );
    return ret;
}

static inline __attribute__((noreturn)) void sys_exit(unsigned long code) {
    __asm__ volatile(
        "syscall"
        :
        : "a"(60UL), "D"(code)
        : "rcx", "r11", "memory"
    );
    __builtin_unreachable();
}

static inline void u32_to_hex8(char *dst, uint32_t v) {
    static const char hex[16] = "0123456789abcdef";
    for (int i = 0; i < 8; ++i) {
        unsigned shift = (unsigned)(28 - 4 * i);
        dst[i] = hex[(v >> shift) & 0xFU];
    }
}

void _start(void) {
    // Mix qNaNs/sNaNs with distinct payloads/sign bits.
    // Different CPUs/toolchains may preserve or canonicalize different NaN payloads.
    __m128 a = ps_from_u32x4(
        0x7FC01234u, // +qNaN payload 0x001234
        0x7FA00001u, // +sNaN payload 0x200001
        0xFFC0DEADu, // -qNaN payload 0x00DEAD
        0x3F800000u  // +1.0f
    );
    __m128 b = ps_from_u32x4(
        0x7FC0BEEFu, // +qNaN payload 0x00BEEF
        0xFFA00002u, // -sNaN payload 0x200002
        0x7FC00000u, // canonical +qNaN
        0x40000000u  // +2.0f
    );

    unsigned out = bits_of_dpps(a, b);
    char msg[] = "bits_of_dpps(a, b) = 0x00000000\n";
    u32_to_hex8(&msg[23], out);
    (void)sys_write(1UL, msg, (unsigned long)(sizeof(msg) - 1U));
    sys_exit(0UL);
}
