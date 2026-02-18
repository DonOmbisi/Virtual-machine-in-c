#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"

/* Simple label -> address table */
typedef struct { char name[64]; int addr; } Label;
typedef struct { Label *items; int n, cap; } SymbolTable;

void sym_init(SymbolTable *t) { t->items = NULL; t->n = 0; t->cap = 0; }
void sym_free(SymbolTable *t) { free(t->items); t->items = NULL; t->n = t->cap = 0; }

int sym_put(SymbolTable *t, const char *name, int addr) {
    for (int i = 0; i < t->n; i++) if (strcmp(t->items[i].name, name) == 0) return 0;
    if (t->n == t->cap) {
        t->cap = t->cap ? t->cap * 2 : 32;
        t->items = (Label*)realloc(t->items, sizeof(Label) * (size_t)t->cap);
        if (!t->items) cvm_panic("sym_put OOM");
    }
    strncpy(t->items[t->n].name, name, 63);
    t->items[t->n].name[63] = '\0';
    t->items[t->n].addr = addr;
    t->n++;
    return 1;
}

int sym_get(SymbolTable *t, const char *name, int *out_addr) {
    for (int i = 0; i < t->n; i++) {
        if (strcmp(t->items[i].name, name) == 0) { *out_addr = t->items[i].addr; return 1; }
    }
    return 0;
}
