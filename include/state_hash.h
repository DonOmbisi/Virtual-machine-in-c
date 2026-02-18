// include/state_hash.h
#ifndef STATE_HASH_H
#define STATE_HASH_H

#include <stdint.h>

uint64_t fnv1a64_hash_i32(const int32_t *buf, int32_t n, uint64_t seed);

#endif
