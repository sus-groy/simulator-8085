#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// todo placeholder with optional message (max 255 chars)
#define TODO(...)                                                                                          \
    do {                                                                                                   \
        char msg_[256];                                                                                    \
        snprintf(msg_, sizeof msg_, " " __VA_ARGS__);                                                      \
        fprintf(stderr, "todo (%s:%d):%s\n", __FILE__, __LINE__, msg_[1] ? msg_ : " not yet implemented"); \
        abort();                                                                                           \
    } while (0)

// Find parity of byte (true for even, false for odd)
bool is_even_parity(uint8_t);

// Find sign of byte (true for minus, false for plus)
bool is_minus(uint8_t);

// Determine whether the byte is 0 or not
bool is_zero(uint8_t);
