#pragma once
#include <setjmp.h>
#include <stdio.h>

static jmp_buf test_jmp;
static void (*test_setup)(void);

// said expr should return an integer (bool)
#define ASSERT(expr, ...)                                                                                \
    do                                                                                                   \
    {                                                                                                    \
        if (!(expr))                                                                                     \
        {                                                                                                \
            fprintf(stderr, "[%s:%d] (%s): assertion '%s' failed", __FILE__, __LINE__, __func__, #expr); \
            fprintf(stderr, " " __VA_ARGS__);                                                            \
            fputs("\n\n", stderr);                                                                       \
            longjmp(test_jmp, 1);                                                                        \
        }                                                                                                \
    } while (0)

typedef void (*test_fn)(void);

static inline int run_tests(const test_fn *funcs, size_t len, const char *file) {
    volatile int failures = 0;
    fputc('\n', stderr);

    for (volatile size_t i = 0; i < len; i++) {
        if (test_setup) test_setup();
        if (setjmp(test_jmp) == 0) funcs[i]();
        else failures++;
    }

    fprintf(stderr, "[%s] %zu tests passed out of %zu\n", file, len - (size_t) failures, len);
    return failures;
}

#define RUN(...)                                                  \
    run_tests(                                                    \
        (const test_fn[]){__VA_ARGS__},                           \
        sizeof((const test_fn[]){__VA_ARGS__}) / sizeof(test_fn), \
        __FILE__)
