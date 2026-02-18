#include <stdio.h>

int test_stack(void);
int test_callstack(void);
int test_vm_arithmetic(void);
int test_branching(void);
int test_calls(void);
int test_verifier(void);
int test_gas(void);
int test_state_hash(void);

int test_factorial(void);
int test_recursion_depth(void);
int test_deterministic_mode(void);

#define RUN(t) do { \
    printf("RUN %-28s\n", #t); \
    int rc = (t)(); \
    printf("%-28s %s\n", #t, rc == 0 ? "OK" : "FAIL"); \
    if (rc != 0) failures++; \
} while(0)

int main(void) {
    int failures = 0;

    RUN(test_stack);
    RUN(test_callstack);
    RUN(test_vm_arithmetic);
    RUN(test_branching);
    RUN(test_calls);
    RUN(test_verifier);
    RUN(test_gas);
    RUN(test_state_hash);

    RUN(test_factorial);
    RUN(test_recursion_depth);
    RUN(test_deterministic_mode);

    if (failures) {
        printf("\nFAILURES: %d\n", failures);
        return 1;
    }
    printf("\nALL TESTS PASSED\n");
    return 0;
}
