#include <stdio.h>
#include <stdlib.h>
#include "bytecode.h"
#include "verifier.h"
#include "vm.h"

int main(int argc, char **argv){
    if(argc < 2){
        fprintf(stderr,"Usage: %s program.cvm [gas] [deterministic(0|1)]\n", argv[0]);
        return 1;
    }

    int gas = (argc >= 3) ? atoi(argv[2]) : DEFAULT_GAS;
    int det = (argc >= 4) ? atoi(argv[3]) : 1;

    Bytecode bc;
    if(!bytecode_load_file(argv[1], &bc)){
        fprintf(stderr,"Failed to load %s\n", argv[1]);
        return 1;
    }

    int max_stack=0;
    if(!verify_bytecode(bc.code, bc.len, &max_stack)){
        fprintf(stderr,"Verification failed\n");
        bytecode_free(&bc);
        return 1;
    }

    VM vm;
    vm_init(&vm, bc.code, bc.len, gas, det);
    int rc = vm_run(&vm);

    printf("VM done (rc=%d) gas_left=%d max_stack=%d state_hash=%llu\n",
           rc, vm.gas, max_stack, (unsigned long long)vm.final_state_hash);

    bytecode_free(&bc);
    return rc;
}
