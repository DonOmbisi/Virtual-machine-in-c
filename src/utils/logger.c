#include <stdio.h>
#include <stdarg.h>

/* Minimal logger. If you already have logging elsewhere, keep this simple. */
static int g_enabled = 0;

void cvm_log_enable(int enabled) { g_enabled = enabled ? 1 : 0; }

void cvm_logf(const char *fmt, ...) {
    if (!g_enabled) return;
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "[cvm] ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
}
