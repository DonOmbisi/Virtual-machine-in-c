#include <assert.h>
#include "callstack.h"

int test_callstack(void) {
    CallStack cs;
    callstack_init(&cs);

    callstack_push(&cs, 11);
    callstack_push(&cs, 22);

    assert(callstack_pop(&cs) == 22);
    assert(callstack_pop(&cs) == 11);

    return 0;
}
