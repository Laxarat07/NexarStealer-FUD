#pragma once
#include <cstdint>
#include <cstddef>

// ════════════════════════════════════════════════════════════════════════════
// NexarCipher - Custom Stream Cipher
// Feistel-inspired S-box + state machine. No known AV signature.
// ════════════════════════════════════════════════════════════════════════════

class NexarCipher {
    uint8_t sbox[256];
    uint8_t rbox[256];
    uint32_t state[8];

    static inline uint32_t rotl(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }

    void init_key(const uint8_t* key, size_t klen) {
        for (int i = 0; i < 256; i++) sbox[i] = (uint8_t)i;

        static const uint32_t MAGIC[8] = {
            0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6,
            0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476
        };

        uint8_t j = 0;
        for (int r = 0; r < 3; r++) {
            for (int i = 0; i < 256; i++) {
                j = (j + sbox[i] + key[i % klen] + (uint8_t)(r * 37)) & 0xFF;
                uint8_t t = sbox[i]; sbox[i] = sbox[j]; sbox[j] = t;
            }
        }

        for (int i = 0; i < 256; i++) rbox[sbox[i]] = (uint8_t)i;

        for (int k = 0; k < 8; k++) {
            state[k] = ((uint32_t)key[(k*4)   % klen] << 24) |
                        ((uint32_t)key[(k*4+1) % klen] << 16) |
                        ((uint32_t)key[(k*4+2) % klen] << 8)  |
                        ((uint32_t)key[(k*4+3) % klen]);
            state[k] ^= MAGIC[k];
        }
    }

    uint8_t next_byte() {
        state[0] = rotl(state[0], 13) ^ state[3];
        state[1] = (state[1] + state[4]) ^ 0xDEADBEEFu;
        state[2] = (state[2] * 1103515245u + 12345u) ^ state[5];
        state[3] ^= (state[6] >> 7) + state[7];
        state[4] = state[0] + state[2];
        state[5] = rotl(state[1], 5) + state[3];
        state[6] = state[4] ^ state[2];
        state[7] = state[5] + state[0] + 0xCAFEBABEu;
        return sbox[(state[0] ^ state[2] ^ state[4] ^ state[6]) & 0xFF];
    }

public:
    void encrypt(const uint8_t* key, size_t klen, uint8_t* data, size_t len) {
        init_key(key, klen);
        for (size_t i = 0; i < len; i++) {
            data[i] ^= next_byte();
            data[i] = sbox[data[i]];
        }
    }

    void decrypt(const uint8_t* key, size_t klen, uint8_t* data, size_t len) {
        init_key(key, klen);
        for (size_t i = 0; i < len; i++) {
            uint8_t ks = next_byte();
            data[i] = rbox[data[i]];
            data[i] ^= ks;
        }
    }
};
