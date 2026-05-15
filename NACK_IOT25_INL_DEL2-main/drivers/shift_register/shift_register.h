#pragma once
#include <stdint.h>

void shift_register_init(void);

void shift_register_write(uint8_t value);

void shift_register_set_bits(uint8_t bits);
void shift_register_clear_bits(uint8_t bits);