// src/gas.c
#include "gas.h"
#include "opcode.h"

int gas_cost(int op) {
    switch (op) {
        case OP_NOP:   return 1;
        case OP_PUSH:  return 2;
        case OP_ADD:
        case OP_SUB:   return 3;
        case OP_MUL:   return 5;
        case OP_DIV:   return 8;
        case OP_DUP:
        case OP_DROP:  return 2;
        case OP_LOAD:
        case OP_STORE: return 4;
        case OP_JMP:   return 3;
        case OP_JZ:    return 4;
        case OP_CALL:  return 20;
        case OP_RET:   return 10;
        case OP_PRINT: return 50;  // expensive side-effect
        case OP_HALT:  return 1;
        default:       return 1000;
    }
}
