#include "vm.h"
#include "opcode.h"

/*
 * Optional: verifier/runtime can use this to reject side-effect ops.
 * Keep it tiny; centralize determinism rules here.
 */

int vm_is_side_effect_opcode(int op) {
    return (op == OP_PRINT);
}
