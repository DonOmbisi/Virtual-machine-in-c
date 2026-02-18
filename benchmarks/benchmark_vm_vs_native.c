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
    while(n > 0) n--;
    return n;
}

int main(void){
    // Bytecode countdown inside a function with one local: local0
    int32_t code[] = {
        OP_PUSH, 1000000,
        OP_CALL, 10, 1,
        OP_HALT,

        OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP,

        // entry @10:
        OP_STORE, 0,
        // loop @12:
        OP_LOAD, 0,
        OP_JZ, 26,
        OP_LOAD, 0,
        OP_PUSH, 1,
        OP_SUB,
        OP_STORE, 0,
        OP_JMP, 12,
        // end @26:
        OP_PUSH, 0,
        OP_RET
    };
    int32_t len = (int32_t)(sizeof(code)/sizeof(code[0]));
    int32_t maxs = 0;
    if(!verify_bytecode(code, len, &maxs)){
        printf("Verifier failed for benchmark program\n");
        return 1;
    }

    const int iters = 40;
    volatile int sink = 0;

    uint64_t t0 = now_ns();
    for(int i=0;i<iters;i++) sink ^= native_countdown(1000000);
    uint64_t t1 = now_ns();

    uint64_t t2 = now_ns();
    for(int i=0;i<iters;i++){
        VM vm;
        vm_init(&vm, code, len, 200000000, 1);
        (void)vm_run(&vm);
        sink ^= (int)vm.final_state_hash;
    }
    uint64_t t3 = now_ns();

    double native_ms = (double)(t1-t0)/1e6;
    double vm_ms     = (double)(t3-t2)/1e6;

    printf("Native: %.3f ms\n", native_ms);
    printf("VM:     %.3f ms\n", vm_ms);
    printf("Slowdown: %.2fx\n", vm_ms/native_ms);
    printf("Verifier max stack depth: %d\n", maxs);
    (void)sink;
    return 0;
}
