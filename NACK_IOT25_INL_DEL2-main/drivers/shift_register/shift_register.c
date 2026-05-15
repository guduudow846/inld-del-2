#include <avr/io.h>
#include <util/delay.h>
#include "spi.h"
#include "shift_register.h"

#define LATCH_PIN PD2

static uint8_t state = 0;

static void latch(void)
{
    PORTD |= (1 << LATCH_PIN);
    _delay_us(1);
    PORTD &= ~(1 << LATCH_PIN);
}

void shift_register_init(void)
{
    DDRD |= (1 << LATCH_PIN);
    PORTD &= ~(1 << LATCH_PIN);

    state = 0;
    spi_init();

    shift_register_write(0x00);
}

void shift_register_write(uint8_t value)
{
    state = value;
    spi_transfer(state);
    latch();
}

void shift_register_set_bits(uint8_t bits)
{
    state |= bits;
    shift_register_write(state);
}

void shift_register_clear_bits(uint8_t bits)
{
    state &= ~bits;
    shift_register_write(state);
}