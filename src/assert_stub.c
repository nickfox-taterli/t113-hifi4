#include <stdio.h>

void __assert_func(const char *file, int line, const char *func,
                   const char *expr)
{
    printf("assert failed: %s:%d %s: %s\n",
           file ? file : "?", line,
           func ? func : "?", expr ? expr : "?");
    /* Trap here to aid debugging */
    while (1) {
        /* spin */
    }
}
