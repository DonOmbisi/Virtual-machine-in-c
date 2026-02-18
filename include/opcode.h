#ifndef OPCODE_H
#define OPCODE_H

typedef enum {
    OP_NOP = 0,
    OP_PUSH,        // PUSH imm
    OP_ADD,         // a b -> a+b
    OP_SUB,
    OP_MUL,
    OP_DIV,         // traps on div by 0

    OP_DUP,         // x -> x x
    OP_DROP,        // x ->

    OP_LOAD,        // LOAD slot (relative to frame base)
    OP_STORE,       // STORE slot

    OP_JMP,         // JMP addr
    OP_JZ,          // JZ addr   (pops cond)

    OP_CALL,        // CALL addr nlocals
    OP_RET,         // RET (pops return value, returns it to caller)

    OP_PRINT,       // PRINT (pops and prints) - disallowed in deterministic mode
    OP_HALT
} OpCode;

#endif
