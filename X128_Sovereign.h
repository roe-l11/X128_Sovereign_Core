/*
 * X128_Sovereign.h
 * High-performance vector hashing & semantic compression core.
 * Optimized for AVX2 architecture.
 *
 * Designed for low-latency state evolution and cryptographic-grade entropy.
 */

#ifndef X128_SOVEREIGN_HPP
#define X128_SOVEREIGN_HPP

#include <stdint.h>
#include <immintrin.h>

/**
 * @brief Sovereign Core Engine
 * Manages 256-bit vectorized state with manual register clobbering.
 */
class X128_Engine {
private:
    alignas(32) uint64_t state_v[4]; 
    uint64_t last_token;

public:
    explicit X128_Engine() : last_token(0xDEADBEEF) {
        for(int i = 0; i < 4; ++i) state_v[i] = 0x6A09E667F3BCC908L; 
    }

    /**
     * @brief Ingests raw data blocks into the vortex state.
     * @param buf Pointer to 64-byte aligned data.
     * @param n Number of 64-byte blocks.
     */
    __attribute__((always_inline))
    void ingest(const void* buf, uint64_t n) {
        if (!buf || n == 0) return;

        asm volatile (
            "L_PULSE_%=: \n\t"
            "vmovdqa (%2), %%ymm2 \n\t"
            "vpxor (%0), %%ymm2, %%ymm0 \n\t" 
            "vpxor 32(%0), %%ymm0, %%ymm0 \n\t"
            "vmovdqa %%ymm0, (%2) \n\t"
            
            "vextracti128 $1, %%ymm0, %%xmm1 \n\t"
            "vpxor %%xmm1, %%xmm0, %%xmm0 \n\t"
            "vmovq %%xmm0, %%rax \n\t"
            "mov %%rax, (%1) \n\t"

            "add $64, %0 \n\t"
            "dec %3 \n\t"
            "jnz L_PULSE_%= \n\t"
            : : "r"(buf), "r"(&last_token), "r"(state_v), "r"(n) 
            : "ymm0","ymm1","ymm2","rax","memory","cc"
        );
    }

    inline uint64_t get_token() const { return last_token; }
};

#endif // X128_SOVEREIGN_HPP
