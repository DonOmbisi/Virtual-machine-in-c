#include <stdio.h>
#include "assembler.h"
#include "bytecode.h"

int main(int argc, char **argv){
    if(argc != 3){
        fprintf(stderr,"Usage: %s input.asm output.cvm\n", argv[0]);
        return 1;
    }

    AsmProgram p;
    if(!assemble_file(argv[1], &p)) return 1;

    if(!bytecode_save_file(argv[2], p.code, p.len)){
        fprintf(stderr,"Failed to write %s\n", argv[2]);
        asm_free(&p);
        return 1;
    }

    asm_free(&p);
    printf("Assembled -> %s\n", argv[2]);
    return 0;
}
