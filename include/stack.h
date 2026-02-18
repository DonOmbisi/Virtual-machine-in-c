// include/stack.h
#ifndef STACK_H
#define STACK_H

#include "config.h"

typedef struct {
    int32_t data[VALUE_STACK_SIZE];
    int32_t sp;
} Stack;

void stack_init(Stack *s);
void stack_push(Stack *s, int32_t v);
int32_t stack_pop(Stack *s);
int32_t stack_peek(const Stack *s);

#endif
