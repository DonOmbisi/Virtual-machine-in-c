// include/vm.h
#ifndef VM_H
#define VM_H

#include <stdint.h>
#include "config.h"
#include "stack.h"
#include "callstack.h"

typedef struct {
    const int32_t *code;
    int32_t code_len;

    int32_t ip;
    int32_t running;

    int32_t gas;
    int32_t deterministic; // 1=disallow PRINT

    int trapped;
    char trap_msg[128];
    
    Stack vstack;
    CallStack cstack;

    int32_t locals_stack[LOCALS_STACK_SIZE];
    int32_t fp;   // frame base in locals_stack
    int32_t lsp;  // locals stack pointer (next free)

    uint64_t final_state_hash;
} VM;

void vm_init(VM *vm, const int32_t *code, int32_t code_len, int32_t gas, int32_t deterministic);
int  vm_run(VM *vm); // returns 0 ok, nonzero error

// Locals helpers (frame-relative)
int32_t vm_local_get(VM *vm, int32_t slot);
void    vm_local_set(VM *vm, int32_t slot, int32_t v);

// Call/return helpers
int vm_call(VM *vm, int32_t addr, int32_t nlocals);
int vm_ret(VM *vm);


#endif
