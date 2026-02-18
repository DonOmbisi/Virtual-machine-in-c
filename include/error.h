#ifndef CVM_ERROR_H
#define CVM_ERROR_H

#include <stdarg.h>

typedef enum {
    CVM_OK = 0,
    CVM_ERR = 1,
    CVM_ERR_OOM = 2,
    CVM_ERR_IO = 3,
    CVM_ERR_PARSE = 4,
    CVM_ERR_VERIFY = 5,
    CVM_ERR_TRAP = 6
} cvm_status_t;

/* Print an error message and exit(1). Use for unrecoverable internal errors. */
void cvm_panic(const char *fmt, ...);

/* Print a non-fatal error message to stderr (no exit). */
void cvm_errorf(const char *fmt, ...);

#endif
