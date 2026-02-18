// include/callstack.h
#ifndef CALLSTACK_H
#define CALLSTACK_H

#include "config.h"

typedef struct {
    int32_t data[CALL_STACK_SIZE];
    int32_t sp;
} CallStack;

void callstack_init(CallStack *cs);
void callstack_push(CallStack *cs, int32_t v);
int32_t callstack_pop(CallStack *cs);

#endif

