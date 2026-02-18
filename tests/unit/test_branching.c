#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_branching(void) {
    // PUSH 0; JZ to PUSH 42; HALT; PUSH 99; HALT
    int32_t code[] = {
        OP_PUSH, 0,
        OP_JZ, 7,
        OP_PUSH, 99,
        OP_HALT,
        OP_PUSH, 42,
        OP_HALT
    };
    VM vm;
    vm_init(&vm, code, (int32_t)(sizeof(code)/sizeof(code[0])), 10000, 1);
    assert(vm_run(&vm) == 0);
    assert(vm.vstack.data[vm.vstack.sp - 1] == 42);
    return 0;
}
