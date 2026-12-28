#pragma once
#include <stdint.h>
#include <stdbool.h>

// Find parity of byte (true for even, false for odd)
bool is_even_parity(uint8_t);

// Find sign of byte (true for minus, false for plus)
bool is_minus(uint8_t);

// Determine whether the byte is 0 or not
bool is_zero(uint8_t);
