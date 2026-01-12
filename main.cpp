#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdint>
#include <pmmintrin.h>  // SSE3

// IEEE 754 single precision constants
const uint32_t POS_INF = 0x7F800000;
const uint32_t NEG_INF = 0xFF800000;

// Helper function to convert uint32_t to float
float uint32_to_float(uint32_t bits) {
    float result;
    std::memcpy(&result, &bits, sizeof(float));
    return result;
}

// Helper function to convert float to hex representation
uint32_t float_to_hex(float f) {
    uint32_t result;
    std::memcpy(&result, &f, sizeof(float));
    return result;
}

// Show that inf - inf gets different (bitwise) results
void example1_inf_subtraction() {
    float inf = uint32_to_float(POS_INF);
    float result = inf - inf;

    std::cout << "Inf Subtraction: 0x"
              << std::hex << std::setw(8) << std::setfill('0')
              << float_to_hex(result) << std::endl;
}

// This is basically the same as example 1, but we do *addition* of pos inf with neg inf in all lanes.
void example2_avx_inf_addition() {
    float inf = uint32_to_float(POS_INF);
    float neg_inf = uint32_to_float(NEG_INF);

    // Create vectors with inf and -inf
    __m128 v1 = _mm_set_ps(inf, inf, inf, inf);
    __m128 v2 = _mm_set_ps(neg_inf, neg_inf, neg_inf, neg_inf);

    // Add inf + (-inf)
    __m128 result = _mm_add_ps(v1, v2);

    // Extract results
    float results[4];
    _mm_store_ps(results, result);

    std::cout << "AVX Inf Addition: ";
    for (int i = 0; i < 4; i++) {
        std::cout << "0x" << std::hex << std::setw(8) << std::setfill('0')
                  << float_to_hex(results[i]) << " ";
    }
    std::cout << std::endl;
}

int main() {
    example1_inf_subtraction();
    example2_avx_inf_addition();

    return 0;
}
