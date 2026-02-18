#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bytecode.h"

static int write_u32(FILE *f, uint32_t v) {
    return fwrite(&v, sizeof(uint32_t), 1, f) == 1;
}

static int read_u32(FILE *f, uint32_t *out) {
    return fread(out, sizeof(uint32_t), 1, f) == 1;
}

int bytecode_save_file(const char *path, const int32_t *code, int32_t len) {
    FILE *f = fopen(path, "wb");
    if (!f) return 0;

    const char magic[4] = {'C','V','M','1'};
    if (fwrite(magic, 1, 4, f) != 4) { fclose(f); return 0; }

    if (!write_u32(f, 1u)) { fclose(f); return 0; }                 // version
    if (!write_u32(f, (uint32_t)len)) { fclose(f); return 0; }       // length

    if (len > 0) {
        if (fwrite(code, sizeof(int32_t), (size_t)len, f) != (size_t)len) {
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    return 1;
}

int bytecode_load_file(const char *path, Bytecode *out) {
    memset(out, 0, sizeof(*out));

    FILE *f = fopen(path, "rb");
    if (!f) return 0;

    char magic[4];
    if (fread(magic, 1, 4, f) != 4) { fclose(f); return 0; }
    if (memcmp(magic, "CVM1", 4) != 0) { fclose(f); return 0; }

    uint32_t version = 0, len = 0;
    if (!read_u32(f, &version)) { fclose(f); return 0; }
    if (!read_u32(f, &len)) { fclose(f); return 0; }
    if (version != 1u) { fclose(f); return 0; }

    int32_t *code = (int32_t*)malloc(sizeof(int32_t) * (size_t)len);
    if (!code) { fclose(f); return 0; }

    if (len > 0) {
        if (fread(code, sizeof(int32_t), (size_t)len, f) != (size_t)len) {
            free(code);
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    out->code = code;
    out->len = (int32_t)len;
    return 1;
}

void bytecode_free(Bytecode *bc) {
    if (bc && bc->code) {
        free(bc->code);
        bc->code = NULL;
        bc->len = 0;
    }
}
