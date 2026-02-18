#include <assert.h>
#include "stack.h"

int test_stack(void) {
    Stack s;
    stack_init(&s);

    stack_push(&s, 5);
    stack_push(&s, 10);

    assert(stack_pop(&s) == 10);
    assert(stack_pop(&s) == 5);

    return 0;
}
