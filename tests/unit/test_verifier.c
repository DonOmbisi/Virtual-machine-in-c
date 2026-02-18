#include <assert.h>
#include <stdint.h>
#include "verifier.h"
#include "opcode.h"

int test_verifier(void) {
    int32_t maxs = 0;
    int32_t ok[] = { OP_PUSH, 1, OP_PUSH, 2, OP_ADD, OP_HALT };
    assert(verify_bytecode(ok, (int32_t)(sizeof(ok)/sizeof(ok[0])), &maxs) == 1);

    // Underflow: ADD with empty stack
    int32_t bad[] = { OP_ADD, OP_HALT };
    assert(verify_bytecode(bad, (int32_t)(sizeof(bad)/sizeof(bad[0])), &maxs) == 0);

    return 0;
}
