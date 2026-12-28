#include <stdint.h>
#include "testframe.h"
#include "util.h"

static void test_is_zero(void) {
    uint8_t val = 0x00;
    ASSERT(is_zero(val), "expected %02x to be zero", val);

    val = 0x21;
    ASSERT(!is_zero(val), "expected %02x to be non-zero", val);
}

static void test_is_even_parity(void) {
    uint8_t val = 0xFF;
    ASSERT(is_even_parity(val), "expected %02x to have even parity", val);

    val = 0x32;
    ASSERT(!is_even_parity(val), "expected %02x to have odd parity", val);
}

static void test_is_minus(void) {
    uint8_t val = 0x9A;
    ASSERT(is_minus(val), "expected %02x to be negative", val);

    val = 0x21;
    ASSERT(!is_minus(val), "expected %02x to be non-negative", val);
}

int main(void) {
    return RUN(test_is_zero, test_is_even_parity, test_is_minus);
}
