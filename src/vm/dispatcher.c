#include "dispatcher.h"
#include "opcode.h"
#include "stack.h"
#include "vm.h"

/*
 * Optional dispatch table (function pointers).
 * If you keep using switch dispatch in execution.c, that's fine.
 * This table is useful for benchmarking alternative dispatch methods.
 */

static void op_nop(VM *vm) { (void)vm; }

static void op_push(VM *vm) {
    int32_t imm = vm->code[vm->ip++];
    stack_push(&vm->vstack, imm);
}

static void op_add(VM *vm) {
    int32_t b = stack_pop(&vm->vstack);
    int32_t a = stack_pop(&vm->vstack);
    stack_push(&vm->vstack, a + b);
}

static void op_halt(VM *vm) { vm->running = 0; }

cvm_op_handler *cvm_dispatch_table(void) {
    static cvm_op_handler table[OP_HALT + 1] = {0};

    // Initialize once
    static int inited = 0;
    if (!inited) {
        table[OP_NOP]  = op_nop;
        table[OP_PUSH] = op_push;
        table[OP_ADD]  = op_add;
        table[OP_HALT] = op_halt;
        inited = 1;
    }
    return table;
}
