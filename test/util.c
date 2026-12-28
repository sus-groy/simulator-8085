#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "util.h"

int test_is_zero() {
    uint8_t val = 0x00;
    if (is_zero(val) != true) {
        fprintf(stderr, "[ERROR] (test_is_zero): Expected %02x to be zero\n", val);
        return 1;
    }
    val = 0x21;
    if (is_zero(val) != false) {
        fprintf(stderr, "[ERROR] (test_is_zero): Expected %02x to be non-zero\n", val);
        return 1;
    }
    return 0;
}

int test_is_even_parity() {
    uint8_t val = 0xFF;
    if (is_even_parity(val) != true) {
        fprintf(stderr, "[ERROR] (test_is_even_parity): Expected %02x to have even parity\n", val);
        return 1;
    }
    val = 0x32;
    if (is_even_parity(val) != false) {
        fprintf(stderr, "[ERROR] (test_is_even_parity): Expected %02x to have odd parity\n", val);
        return 1;
    }
    return 0;
}

int test_is_minus() {
    uint8_t val = 0x9A;
    if (is_minus(val) != true) {
        fprintf(stderr, "[ERROR] (test_is_minus): Expected %02x to be negative\n", val);
        return 1;
    }
    val = 0x21;
    if (is_minus(val) != false) {
        fprintf(stderr, "[ERROR] (test_is_minus): Expected %02x to be non-negative\n", val);
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    int (*test_funcs[])() = {test_is_zero, test_is_even_parity, test_is_minus};
    int num_tests = sizeof(test_funcs) / sizeof(test_funcs[0]);
    for (int i = 0; i < num_tests; i++) failures += test_funcs[i]();
    fprintf(stderr, "[TEST] (util) %d tests passed out of %d\n", num_tests - failures, num_tests);
    return failures;
}