#include <stdlib.h>
#include <string.h>
#include "memory.h"

int cvm_mem_init(CVMMemory *m, size_t capacity) {
    m->heap = (uint8_t*)malloc(capacity);
    if (!m->heap) return 0;
    m->capacity = capacity;
    m->used = 0;
    memset(m->heap, 0, capacity);
    return 1;
}

void cvm_mem_free(CVMMemory *m) {
    if (m->heap) free(m->heap);
    m->heap = NULL;
    m->capacity = 0;
    m->used = 0;
}

void *cvm_mem_alloc(CVMMemory *m, size_t n) {
    if (!m->heap) return NULL;
    if (m->used + n > m->capacity) return NULL;
    void *p = m->heap + m->used;
    m->used += n;
    return p;
}
