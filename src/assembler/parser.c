#include <ctype.h>
#include <string.h>

/* Minimal helpers: detect label definitions and uppercase mnemonics */

int asm_is_label_def(const char *line) {
    size_t n = strlen(line);
    return (n > 0 && line[n - 1] == ':');
}

void asm_upcase(char *s) {
    for (char *p = s; *p; p++) *p = (char)toupper((unsigned char)*p);
}
