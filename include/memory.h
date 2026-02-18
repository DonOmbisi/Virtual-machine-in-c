#ifndef CVM_MEMORY_H
#define CVM_MEMORY_H

#include <stddef.h>
#include <stdint.h>

/*
 * Minimal heap/allocator interface (stub for now).
 * Useful for later: strings, arrays, objects, GC.
 */
typedef struct {
    uint8_t *heap;
    size_t   capacity;
    size_t   used;
} CVMMemory;

int  cvm_mem_init(CVMMemory *m, size_t capacity);
void cvm_mem_free(CVMMemory *m);

/* Bump allocator: returns pointer into heap or NULL if out of memory. */
void *cvm_mem_alloc(CVMMemory *m, size_t n);

#endif
