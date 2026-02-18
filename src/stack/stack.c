// src/stack.c
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void stack_init(Stack *s) { s->sp = 0; }

void stack_push(Stack *s, int32_t v) {
    if (s->sp >= VALUE_STACK_SIZE) {
        fprintf(stderr, "Value stack overflow\n");
        exit(1);
    }
    s->data[s->sp++] = v;
}

int32_t stack_pop(Stack *s) {
    if (s->sp <= 0) {
        fprintf(stderr, "Value stack underflow\n");
        exit(1);
    }
    return s->data[--s->sp];
}

int32_t stack_peek(const Stack *s) {
    if (s->sp <= 0) {
        fprintf(stderr, "Value stack empty\n");
        exit(1);
    }
    return s->data[s->sp - 1];
}

