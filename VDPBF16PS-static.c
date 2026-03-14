#include <immintrin.h>
#include <stdint.h>

static inline unsigned bits_of_vdpbf16ps(__m256 acc, __m256bh b, __m256bh c) {
    __m256 r = _mm256_dpbf16_ps(acc, b, c);
    return (unsigned)_mm_cvtsi128_si32(_mm_castps_si128(_mm256_castps256_ps128(r)));
}

static inline __m256 ps_from_u32x8(uint32_t x0, uint32_t x1, uint32_t x2, uint32_t x3,
                                   uint32_t x4, uint32_t x5, uint32_t x6, uint32_t x7) {
    __m256i i = _mm256_setr_epi32((int)x0, (int)x1, (int)x2, (int)x3,
                                  (int)x4, (int)x5, (int)x6, (int)x7);
    return _mm256_castsi256_ps(i);
}

static inline __m256bh bf16_from_u16x16(
    uint16_t x0, uint16_t x1, uint16_t x2, uint16_t x3,
    uint16_t x4, uint16_t x5, uint16_t x6, uint16_t x7,
    uint16_t x8, uint16_t x9, uint16_t x10, uint16_t x11,
    uint16_t x12, uint16_t x13, uint16_t x14, uint16_t x15) {
    __m256i i = _mm256_setr_epi16((short)x0, (short)x1, (short)x2, (short)x3,
                                  (short)x4, (short)x5, (short)x6, (short)x7,
                                  (short)x8, (short)x9, (short)x10, (short)x11,
                                  (short)x12, (short)x13, (short)x14, (short)x15);
    return (__m256bh)i;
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
    __m256 acc = ps_from_u32x8(
        0x7FC12345u, 0xFFC23456u, 0x7FC34567u, 0xFFC45678u,
        0x7FC56789u, 0xFFC6789Au, 0x7FC789ABu, 0xFFC89ABCu
    );
    __m256bh b = bf16_from_u16x16(
        0x7FC1u, 0x7F81u, 0xFFC2u, 0xFF82u,
        0x7FC3u, 0x7F83u, 0xFFC4u, 0xFF84u,
        0x7FC5u, 0x7F85u, 0xFFC6u, 0xFF86u,
        0x7FC7u, 0x7F87u, 0xFFC8u, 0xFF88u
    );
    __m256bh c = bf16_from_u16x16(
        0x7FC9u, 0xFF89u, 0x7FCAu, 0xFF8Au,
        0x7FCBu, 0xFF8Bu, 0x7FCCu, 0xFF8Cu,
        0x7FCDu, 0xFF8Du, 0x7FCEu, 0xFF8Eu,
        0x7FCFu, 0xFF8Fu, 0x7FD0u, 0xFF90u
    );

    unsigned out = bits_of_vdpbf16ps(acc, b, c);
    enum { HEX_OFFSET = sizeof("bits_of_vdpbf16ps(acc, b, c) = 0x") - 1 };
    char msg[] = "bits_of_vdpbf16ps(acc, b, c) = 0x00000000\n";
    u32_to_hex8(&msg[HEX_OFFSET], out);
    (void)sys_write(1UL, msg, (unsigned long)(sizeof(msg) - 1U));
    sys_exit(0UL);
}
