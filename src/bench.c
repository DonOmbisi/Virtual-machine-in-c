#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include "vm.h"
#include "opcode.h"
#include "verifier.h"

static uint64_t now_ns(void){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec*1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int native_countdown(int n){
    int x=n;
    while(x>0) x--;
    return x;
}

int main(void){
    // VM program: countdown using locals and loop
    // locals[0] = n
    // loop: load0; jz end; push1; sub; store0; jmp loop; end: push0; halt
    int32_t code[] = {
        OP_PUSH, 1000000,   // n
        OP_CALL, 10, 1,     // call entry @10, 1 local
        OP_HALT,

        // padding to align entry at ip=10 (not required, but nice)
        OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP,

        // entry @10:
        OP_STORE, 0,        // local0 = n (pops n)
        // loop @12:
        OP_LOAD, 0,         // push local0
        OP_JZ, 26,          // if 0 -> end (pops cond)
        OP_LOAD, 0,
        OP_PUSH, 1,
        OP_SUB,
        OP_STORE, 0,
        OP_JMP, 12,
        // end @26:
        OP_PUSH, 0,
        OP_RET              // returns 0
    };

    int len = (int)(sizeof(code)/sizeof(code[0]));
    int max_stack=0;
    if(!verify_bytecode(code, len, &max_stack)){
        printf("Benchmark bytecode did not verify\n");
        return 1;
    }

    const int iters = 50;

    // Native timing
    uint64_t t0 = now_ns();
    volatile int sink = 0;
    for(int i=0;i<iters;i++){
        sink ^= native_countdown(1000000);
    }
    uint64_t t1 = now_ns();

    // VM timing
    uint64_t t2 = now_ns();
    for(int i=0;i<iters;i++){
        VM vm;
        vm_init(&vm, code, len, 200000000, 1);
        (void)vm_run(&vm);
        sink ^= (int)vm.final_state_hash;
    }
    uint64_t t3 = now_ns();

    double native_ms = (double)(t1 - t0)/1e6;
    double vm_ms     = (double)(t3 - t2)/1e6;

    printf("Native: %.3f ms\n", native_ms);
    printf("VM:     %.3f ms\n", vm_ms);
    printf("Slowdown: %.2fx\n", vm_ms/native_ms);
    printf("Max stack observed by verifier: %d\n", max_stack);
    (void)sink;
    return 0;
}
