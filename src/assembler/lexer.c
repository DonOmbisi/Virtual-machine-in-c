#include <ctype.h>
#include <string.h>
#include "error.h"

/*
 * Minimal line-based lexer helpers:
 * - strips comments (# or ;)
 * - trims whitespace
 */

static void trim(char *s) {
    char *p = s;
    while (*p && isspace((unsigned char)*p)) p++;
    if (p != s) memmove(s, p, strlen(p) + 1);
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
}

void asm_strip_comment(char *line) {
    for (char *p = line; *p; p++) {
        if (*p == '#' || *p == ';') { *p = '\0'; break; }
    }
    trim(line);
}
