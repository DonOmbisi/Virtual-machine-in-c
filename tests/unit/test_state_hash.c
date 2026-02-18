#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_state_hash(void) {
    int32_t code[] = { OP_PUSH, 10, OP_PUSH, 20, OP_ADD, OP_HALT };
    VM vm1, vm2;

    vm_init(&vm1, code, (int32_t)(sizeof(code)/sizeof(code[0])), 10000, 1);
    vm_init(&vm2, code, (int32_t)(sizeof(code)/sizeof(code[0])), 10000, 1);

    assert(vm_run(&vm1) == 0);
    assert(vm_run(&vm2) == 0);
    assert(vm1.final_state_hash == vm2.final_state_hash);
    return 0;
}
