#include <assert.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"

int test_deterministic_mode(void) {
    int32_t code[] = { OP_PUSH, 7, OP_PRINT, OP_HALT };
    VM vm;
    vm_init(&vm, code, (int32_t)(sizeof(code)/sizeof(code[0])), 10000, 1); // deterministic=1
    // should fail (PRINT disallowed). vm_run returns nonzero on trap in most designs.
    int rc = vm_run(&vm);
    assert(rc != 0);
    return 0;
}
