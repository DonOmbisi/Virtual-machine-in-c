#ifndef CVM_BYTECODE_H
#define CVM_BYTECODE_H

#include <stdint.h>

typedef struct {
    int32_t *code;
    int32_t len;
} Bytecode;

int  bytecode_save_file(const char *path, const int32_t *code, int32_t len);
int  bytecode_load_file(const char *path, Bytecode *out);
void bytecode_free(Bytecode *bc);

#endif
