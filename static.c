#include <immintrin.h>
#include <stdint.h>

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

static void __attribute__((used)) start_c(void);

__asm__(
    ".global _start\n"
    "_start:\n"
    "    andq $-16, %rsp\n"
    "    call start_c\n"
);

static void start_c(void) {
    // Mix qNaNs/sNaNs with distinct payloads/sign bits.
    // Different CPUs/toolchains may preserve or canonicalize different NaN payloads.
    __m256 a = ps_from_u32x8(
        0x7FC01234u, // +qNaN payload 0x001234
        0x7FA00001u, // +sNaN payload 0x200001
        0xFFC0DEADu, // -qNaN payload 0x00DEAD
        0x3F800000u, // +1.0f
        0x7FC05678u, // +qNaN payload 0x005678
        0x7FA00003u, // +sNaN payload 0x200003
        0xFFC0C0DEu, // -qNaN payload 0x00C0DE
        0x40400000u  // +3.0f
    );
    __m256 b = ps_from_u32x8(
        0x7FC0BEEFu, // +qNaN payload 0x00BEEF
        0xFFA00002u, // -sNaN payload 0x200002
        0x7FC00000u, // canonical +qNaN
        0x40000000u, // +2.0f
        0x7FC0FACEu, // +qNaN payload 0x00FACE
        0xFFA00004u, // -sNaN payload 0x200004
        0x7FC00001u, // +qNaN alternate payload
        0x40800000u  // +4.0f
    );

    unsigned out = bits_of_vdpps(a, b);
    char msg[] = "bits_of_vdpps(a, b) = 0x00000000\n";
    u32_to_hex8(&msg[24], out);
    (void)sys_write(1UL, msg, (unsigned long)(sizeof(msg) - 1U));
    sys_exit(0UL);
}
