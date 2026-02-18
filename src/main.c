#include "vm.h"
#include "verifier.h"
#include "opcode.h"

int main() {

    int program[] = {
        OP_PUSH, 5,
        OP_PUSH, 3,
        OP_ADD,
        OP_HALT
    };

    int size = sizeof(program) / sizeof(int);

    if (!verify(program, size)) {
        return 1;
    }

    VM vm;
    vm_init(&vm, program, size);
    vm_run(&vm);

    return 0;
}
