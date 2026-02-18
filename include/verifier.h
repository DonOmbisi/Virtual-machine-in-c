#ifndef VERIFIER_H
#define VERIFIER_H

#include <stdint.h>

int verify_bytecode(const int32_t *code, int32_t len, int32_t *out_max_stack);

#endif
