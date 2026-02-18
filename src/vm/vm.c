// src/vm.c
#include <stdio.h>
#include <stdlib.h>
#include "vm.h"
#include "opcode.h"
#include "gas.h"
#include "state_hash.h"
#include <string.h>

static void trap(VM *vm, const char *msg) {
    vm->trapped = 1;
    strncpy(vm->trap_msg, msg, sizeof(vm->trap_msg) - 1);
    vm->trap_msg[sizeof(vm->trap_msg) - 1] = '\0';
    vm->running = 0;
}

void vm_init(VM *vm, const int32_t *code, int32_t code_len, int32_t gas, int32_t deterministic) {
    vm->code = code;
    vm->code_len = code_len;
    vm->ip = 0;
    vm->running = 1;
    vm->gas = (gas > 0) ? gas : DEFAULT_GAS;
    vm->deterministic = deterministic ? 1 : 0;

    stack_init(&vm->vstack);
    callstack_init(&vm->cstack);

    vm->fp = 0;
    vm->lsp = 0;

    for (int i = 0; i < LOCALS_STACK_SIZE; i++) vm->locals_stack[i] = 0;

    vm->trapped = 0;
    vm->trap_msg[0] = '\0';

    vm->final_state_hash = 0;
}


// Safe fetch helpers
static int32_t fetch_i32(VM *vm) {
    if (vm->ip < 0 || vm->ip >= vm->code_len) {
        fprintf(stderr, "VM TRAP: IP out of bounds (ip=%d len=%d)\n", vm->ip, vm->code_len);
        exit(1);
    }
    return vm->code[vm->ip++];
}


static void ensure_locals(VM *vm, int32_t need) {
    if (vm->lsp + need > LOCALS_STACK_SIZE) trap(vm, "locals stack overflow");
}

static int32_t local_get(VM *vm, int32_t slot) {
    int32_t idx = vm->fp + slot;
    if (idx < 0 || idx >= vm->lsp) trap(vm, "local load out of bounds");
    return vm->locals_stack[idx];
}

static void local_set(VM *vm, int32_t slot, int32_t v) {
    int32_t idx = vm->fp + slot;
    if (idx < 0 || idx >= vm->lsp) trap(vm, "local store out of bounds");
    vm->locals_stack[idx] = v;
}

int vm_run(VM *vm) {
    while (vm->running) {
        int32_t op = fetch_i32(vm);

        if (vm->trapped) break;

        // Gas
        vm->gas -= gas_cost(op);
        if (vm->gas < 0) {
            fprintf(stderr, "Out of gas\n");
            return 2;
        }

        switch (op) {
            case OP_NOP:
                break;

            case OP_PUSH: {
                int32_t imm = fetch_i32(vm);
                stack_push(&vm->vstack, imm);
                break;
            }

            case OP_ADD: {
                int32_t b = stack_pop(&vm->vstack);
                int32_t a = stack_pop(&vm->vstack);
                stack_push(&vm->vstack, a + b);
                break;
            }

            case OP_SUB: {
                int32_t b = stack_pop(&vm->vstack);
                int32_t a = stack_pop(&vm->vstack);
                stack_push(&vm->vstack, a - b);
                break;
            }

            case OP_MUL: {
                int32_t b = stack_pop(&vm->vstack);
                int32_t a = stack_pop(&vm->vstack);
                stack_push(&vm->vstack, a * b);
                break;
            }

            case OP_DIV: {
                int32_t b = stack_pop(&vm->vstack);
                int32_t a = stack_pop(&vm->vstack);
                if (b == 0) { trap(vm, "division by zero"); break; }
                stack_push(&vm->vstack, a / b);
                break;
            }

            case OP_DUP: {
                int32_t x = stack_peek(&vm->vstack);
                stack_push(&vm->vstack, x);
                break;
            }

            case OP_DROP: {
                (void)stack_pop(&vm->vstack);
                break;
            }

            case OP_LOAD: {
                int32_t slot = fetch_i32(vm);
                stack_push(&vm->vstack, local_get(vm, slot));
                break;
            }

            case OP_STORE: {
                int32_t slot = fetch_i32(vm);
                int32_t v = stack_pop(&vm->vstack);
                local_set(vm, slot, v);
                break;
            }

            case OP_JMP: {
                int32_t addr = fetch_i32(vm);
                if (addr < 0 || addr >= vm->code_len) trap(vm, "JMP out of bounds");
                vm->ip = addr;
                break;
            }

            case OP_JZ: {
                int32_t addr = fetch_i32(vm);
                int32_t cond = stack_pop(&vm->vstack);
                if (addr < 0 || addr >= vm->code_len) trap(vm, "JZ out of bounds");
                if (cond == 0) vm->ip = addr;
                break;
            }

            // CALL addr nlocals
            // Calling convention:
            //   - arguments are already on value stack (you decide how many)
            //   - callee uses STORE/LOAD to move args into locals if desired
            // Frame setup:
            //   push return_ip, old_fp, old_lsp
            //   fp = old_lsp
            //   lsp += nlocals (zero-initialized)
            //   ip = addr
            case OP_CALL: {
                int32_t addr = fetch_i32(vm);
                int32_t nlocals = fetch_i32(vm);
                if (addr < 0 || addr >= vm->code_len) { trap(vm, "CALL out of bounds"); break; }
                if (nlocals < 0) { trap(vm, "CALL nlocals < 0"); break; }

                // save frame triple
                callstack_push(&vm->cstack, vm->ip);
                callstack_push(&vm->cstack, vm->fp);
                callstack_push(&vm->cstack, vm->lsp);

                // allocate new frame locals
                vm->fp = vm->lsp;
                ensure_locals(vm, nlocals);
                for (int32_t i = 0; i < nlocals; i++) vm->locals_stack[vm->lsp + i] = 0;
                vm->lsp += nlocals;

                vm->ip = addr;
                break;
            }

            // RET:
            //   pops return value
            //   restores lsp, fp, ip
            //   pushes return value to caller
            case OP_RET: {
                int32_t retv = stack_pop(&vm->vstack);

                int32_t old_lsp = callstack_pop(&vm->cstack);
                int32_t old_fp  = callstack_pop(&vm->cstack);
                int32_t rip     = callstack_pop(&vm->cstack);

                if (old_lsp < 0 || old_lsp > LOCALS_STACK_SIZE) { trap(vm, "RET old_lsp invalid"); break; }
                if (old_fp < 0 || old_fp > old_lsp) { trap(vm, "RET old_fp invalid"); break; }
                if (rip < 0 || rip > vm->code_len) { trap(vm, "RET rip invalid"); break; }

                vm->lsp = old_lsp;
                vm->fp = old_fp;
                vm->ip = rip;

                stack_push(&vm->vstack, retv);
                break;
            }

            case OP_PRINT: {
                if (vm->deterministic) {
                    trap(vm, "PRINT disallowed in deterministic mode"); break;
                }
                int32_t v = stack_pop(&vm->vstack);
                printf("%d\n", v);
                break;
            }

            case OP_HALT:
                vm->running = 0;
                break;

            default: {
                char buf[128];
                // vm->ip already advanced past opcode fetch, so opcode was at ip-1
                snprintf(buf, sizeof(buf), "invalid opcode %d at ip=%d", (int)op, (int)(vm->ip - 1));
                trap(vm, buf);
            }

        }

        if (vm->trapped) break;

    }

    if (vm->trapped) return 1;
    // Deterministic state hash (locals used + value stack)
    uint64_t h = 1469598103934665603ULL;
    h = fnv1a64_hash_i32(vm->locals_stack, vm->lsp, h);
    h = fnv1a64_hash_i32(vm->vstack.data, vm->vstack.sp, h);
    vm->final_state_hash = h;

    return 0;

}
