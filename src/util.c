#include "util.h"

bool is_even_parity(uint8_t val) {
    val ^= val >> 4;
    val ^= val >> 2;
    val ^= val >> 1;

    return !(val & 1);
}

bool is_minus(uint8_t val) {
    return (bool) (val >> 7);
}

bool is_zero(uint8_t val) {
    return (bool) !val;
}
