#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdint.h>

typedef struct {
    int32_t *code;
    int32_t len;
} AsmProgram;

int  assemble_file(const char *asm_path, AsmProgram *out);
void asm_free(AsmProgram *p);

#endif
