#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "verifier.h"
#include "opcode.h"

// operand count for each opcode (immediates)
static int imm_count(int op) {
    switch (op) {
        case OP_PUSH:  return 1;
        case OP_LOAD:  return 1;
        case OP_STORE: return 1;
        case OP_JMP:   return 1;
        case OP_JZ:    return 1;
        case OP_CALL:  return 2; // addr, nlocals
        default:       return 0;
    }
}

// stack delta (approx, WASM-like)
// For CALL, we treat delta 0 (function contract external), RET pops 1.
static int stack_delta(int op) {
    switch (op) {
        case OP_NOP:   return 0;
        case OP_PUSH:  return +1;
        case OP_ADD:
        case OP_SUB:
        case OP_MUL:
        case OP_DIV:   return -1; // consumes 2 produces 1 => -1
        case OP_DUP:   return +1;
        case OP_DROP:  return -1;
        case OP_LOAD:  return +1;
        case OP_STORE: return -1;
        case OP_JMP:   return 0;
        case OP_JZ:    return -1; // pops condition
        case OP_CALL:  return 0;
        case OP_RET:   return -1; // pops return value
        case OP_PRINT: return -1;
        case OP_HALT:  return 0;
        default:       return 999999;
    }
}

static int is_terminator(int op) {
    return (op == OP_HALT || op == OP_RET);
}

static int valid_op(int op) {
    return op >= OP_NOP && op <= OP_HALT;
}

int verify_bytecode(const int32_t *code, int32_t len, int32_t *out_max_stack) {
    if (!code || len <= 0) {
        fprintf(stderr, "verify: empty bytecode\n");
        return 0;
    }

    // 1) Basic pass: validate opcodes and immediate bounds
    for (int32_t ip = 0; ip < len; ) {
        int32_t op = code[ip];
        if (!valid_op(op)) {
            fprintf(stderr, "verify: invalid opcode %d at %d\n", op, ip);
            return 0;
        }
        int ic = imm_count(op);
        if (ip + 1 + ic > len) {
            fprintf(stderr, "verify: truncated immediates at %d\n", ip);
            return 0;
        }

        // Validate jump/call targets are in bounds (address is an ip into code array)
        if (op == OP_JMP || op == OP_JZ) {
            int32_t addr = code[ip + 1];
            if (addr < 0 || addr >= len) {
                fprintf(stderr, "verify: jump target out of bounds at %d -> %d\n", ip, addr);
                return 0;
            }
        }
        if (op == OP_CALL) {
            int32_t addr = code[ip + 1];
            int32_t nlocals = code[ip + 2];
            if (addr < 0 || addr >= len) {
                fprintf(stderr, "verify: call target out of bounds at %d -> %d\n", ip, addr);
                return 0;
            }
            if (nlocals < 0) {
                fprintf(stderr, "verify: call nlocals < 0 at %d\n", ip);
                return 0;
            }
        }

        ip += 1 + ic;
    }

    // 2) WASM-style stack depth propagation with a worklist
    // depth_at[ip] = known stack depth on entry to instruction ip, or -1 unknown
    int32_t *depth_at = (int32_t*)malloc(sizeof(int32_t) * (size_t)len);
    int32_t *work = (int32_t*)malloc(sizeof(int32_t) * (size_t)len);
    if (!depth_at || !work) {
        free(depth_at); free(work);
        fprintf(stderr, "verify: OOM\n");
        return 0;
    }

    for (int32_t i = 0; i < len; i++) depth_at[i] = -1;

    int32_t whead = 0, wtail = 0;
    depth_at[0] = 0;
    work[wtail++] = 0;

    int32_t max_depth = 0;

    while (whead < wtail) {
        int32_t ip = work[whead++];
        int32_t depth = depth_at[ip];
        if (depth < 0) continue;

        int32_t op = code[ip];
        int32_t delta = stack_delta(op);
        if (delta > 100000) {
            fprintf(stderr, "verify: unknown stack effect at %d\n", ip);
            free(depth_at); free(work);
            return 0;
        }

        // underflow check
        if (depth + delta < 0) {
            fprintf(stderr, "verify: stack underflow at ip=%d op=%d depth=%d\n", ip, op, depth);
            free(depth_at); free(work);
            return 0;
        }

        int32_t next_depth = depth + delta;
        if (next_depth > max_depth) max_depth = next_depth;

        // Compute next instruction ip
        int32_t ip_next = ip + 1 + imm_count(op);
        if (ip_next < 0 || ip_next > len) {
            fprintf(stderr, "verify: ip_next invalid from %d\n", ip);
            free(depth_at); free(work);
            return 0;
        }

        // Propagate control flow
        if (op == OP_JMP) {
            int32_t addr = code[ip + 1];
            if (depth_at[addr] == -1) {
                depth_at[addr] = next_depth;
                work[wtail++] = addr;
            } else if (depth_at[addr] != next_depth) {
                fprintf(stderr, "verify: inconsistent stack depth at target %d (was %d now %d)\n",
                        addr, depth_at[addr], next_depth);
                free(depth_at); free(work);
                return 0;
            }
            continue;
        }

        if (op == OP_JZ) {
            int32_t addr = code[ip + 1];
            // branch taken
            if (depth_at[addr] == -1) {
                depth_at[addr] = next_depth;
                work[wtail++] = addr;
            } else if (depth_at[addr] != next_depth) {
                fprintf(stderr, "verify: inconsistent depth at JZ target %d\n", addr);
                free(depth_at); free(work);
                return 0;
            }
            // fallthrough
            if (ip_next < len && !is_terminator(op)) {
                if (depth_at[ip_next] == -1) {
                    depth_at[ip_next] = next_depth;
                    work[wtail++] = ip_next;
                } else if (depth_at[ip_next] != next_depth) {
                    fprintf(stderr, "verify: inconsistent depth at fallthrough %d\n", ip_next);
                    free(depth_at); free(work);
                    return 0;
                }
            }
            continue;
        }

        if (is_terminator(op)) {
            continue;
        }

        if (ip_next < len) {
            if (depth_at[ip_next] == -1) {
                depth_at[ip_next] = next_depth;
                work[wtail++] = ip_next;
            } else if (depth_at[ip_next] != next_depth) {
                fprintf(stderr, "verify: inconsistent stack depth at %d (was %d now %d)\n",
                        ip_next, depth_at[ip_next], next_depth);
                free(depth_at); free(work);
                return 0;
            }
        }
    }

    free(depth_at);
    free(work);

    if (out_max_stack) *out_max_stack = max_depth;
    return 1;
}
