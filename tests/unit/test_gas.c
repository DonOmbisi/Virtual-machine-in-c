#include <assert.h>
#include "gas.h"
#include "opcode.h"

int test_gas(void) {
    assert(gas_cost(OP_PUSH) > 0);
    assert(gas_cost(OP_CALL) > gas_cost(OP_ADD));
    return 0;
}
