#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"
#include "verifier.h"

// factorial(n):
// if n==0 return 1
// else return n * factorial(n-1)
//
// Calling convention here:
// - caller pushes n then CALL fact
// - fact stores n into local0
// - loads local0 to test, etc.
// - returns a value on stack via RET
int main(void){
    // layout:
    // main:
    //   PUSH 5
    //   CALL fact, 1 local
    //   HALT
    // fact:
    //   STORE 0
    //   LOAD 0
    //   JZ base
    //   LOAD 0
    //   LOAD 0
    //   PUSH 1
    //   SUB
    //   CALL fact, 1
    //   MUL
    //   RET
    // base:
    //   PUSH 1
    //   RET

    int32_t fact_addr = 6;

    int32_t code[] = {
        OP_PUSH, 5,
        OP_CALL, fact_addr, 1,
        OP_HALT,

        // fact @6
        OP_STORE, 0,        // local0 = n
        OP_LOAD, 0,         // push n
        OP_JZ, 22,          // if n==0 -> base
        OP_LOAD, 0,         // push n (for mul later)
        OP_LOAD, 0,         // push n
        OP_PUSH, 1,
        OP_SUB,             // n-1
        OP_CALL, fact_addr, 1,
        OP_MUL,
        OP_RET,

        // base @22
        OP_PUSH, 1,
        OP_RET
    };

    int len = (int)(sizeof(code)/sizeof(code[0]));
    int max_stack=0;
    assert(verify_bytecode(code, len, &max_stack));

    VM vm;
    vm_init(&vm, code, len, 2000000, 1);
    int rc = vm_run(&vm);
    assert(rc == 0);

    // After HALT, factorial result should be on top of value stack
    assert(vm.vstack.sp >= 1);
    int32_t result = vm.vstack.data[vm.vstack.sp - 1];
    assert(result == 120);

    printf("test_vm: factorial(5)=%d ok, max_stack=%d\n", result, max_stack);
    return 0;
}
