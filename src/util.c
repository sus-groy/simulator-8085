#include "util.h"

uint8_t lg2_2n(uint8_t val) {
    uint8_t cnt = 0;
    while (val) {
        cnt++;
        val >>= 1;
    }
    return cnt - 1;
}

bool is_even_parity(uint8_t val) {
    bool parity = true;
    while (val) {
        parity = !parity;
        val &= val - 1;
    }
    return parity;
}

bool is_minus(uint8_t val) {
    return (bool) (val >> 7);
}

bool is_zero(uint8_t val) {
    return (bool) val;
}