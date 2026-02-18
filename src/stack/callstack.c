// src/callstack.c
#include <stdio.h>
#include <stdlib.h>
#include "callstack.h"

void callstack_init(CallStack *cs) { cs->sp = 0; }

void callstack_push(CallStack *cs, int32_t v) {
    if (cs->sp >= CALL_STACK_SIZE) {
        fprintf(stderr, "Call stack overflow\n");
        exit(1);
    }
    cs->data[cs->sp++] = v;
}

int32_t callstack_pop(CallStack *cs) {
    if (cs->sp <= 0) {
        fprintf(stderr, "Call stack underflow\n");
        exit(1);
    }
    return cs->data[--cs->sp];
}
