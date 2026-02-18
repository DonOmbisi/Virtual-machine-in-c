#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_calls(void) {
    // main: push 7; call double; halt
    // double: store0; load0; load0; add; ret
    int32_t code[] = {
        OP_PUSH, 7,
        OP_CALL, 6, 1,
        OP_HALT,

        OP_STORE, 0,
        OP_LOAD, 0,
        OP_LOAD, 0,
        OP_ADD,
        OP_RET
    };

    VM vm;
    vm_init(&vm, code, (int32_t)(sizeof(code)/sizeof(code[0])), 200000, 1);
    assert(vm_run(&vm) == 0);
    assert(vm.vstack.data[vm.vstack.sp - 1] == 14);
    return 0;
}
