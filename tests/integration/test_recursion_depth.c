#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_recursion_depth(void) {
    // factorial(8) = 40320
    int32_t fact = 6;
    int32_t code[] = {
        OP_PUSH, 8,
        OP_CALL, fact, 1,
        OP_HALT,

        OP_STORE, 0,
        OP_LOAD, 0,
        OP_JZ, 24,          // ✅ FIX: jump to base case OP_PUSH (index 24)
        OP_LOAD, 0,
        OP_LOAD, 0,
        OP_PUSH, 1,
        OP_SUB,
        OP_CALL, fact, 1,
        OP_MUL,
        OP_RET,

        OP_PUSH, 1,         // base case
        OP_RET
    };

    VM vm;
    vm_init(&vm, code, (int32_t)(sizeof(code)/sizeof(code[0])), 4000000, 1);
    assert(vm_run(&vm) == 0);
    assert(vm.vstack.data[vm.vstack.sp - 1] == 40320);
    return 0;
}

