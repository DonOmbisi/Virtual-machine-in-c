#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_vm_arithmetic(void) {
    int32_t code[] = { OP_PUSH, 10, OP_PUSH, 20, OP_ADD, OP_HALT };
    VM vm;
    vm_init(&vm, code, (int32_t)(sizeof(code)/sizeof(code[0])), 10000, 1);
    assert(vm_run(&vm) == 0);
    assert(vm.vstack.sp >= 1);
    assert(vm.vstack.data[vm.vstack.sp - 1] == 30);
    return 0;
}
