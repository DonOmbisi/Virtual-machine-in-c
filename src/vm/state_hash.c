// src/state_hash.c
#include "state_hash.h"

uint64_t fnv1a64_hash_i32(const int32_t *buf, int32_t n, uint64_t seed) {
    uint64_t h = seed ? seed : 1469598103934665603ULL;
    for (int32_t i = 0; i < n; i++) {
        h ^= (uint64_t)(uint32_t)buf[i];
        h *= 1099511628211ULL;
    }
    return h;
}
