#include "ds1307.h"
#include "twi.h"

#include <avr/io.h>
#include <stdint.h>

static uint8_t dec_to_bcd(uint8_t val)
{
    return ((val / 10) << 4) | (val % 10);
}

static uint8_t bcd_to_dec(uint8_t val)
{
    return ((val >> 4) * 10) + (val & 0x0F);
}

static void ds1307_write_register(uint8_t reg, uint8_t value)
{
    twi_start();

    twi_write((DS1307_ADDR << 1) | 0);
    twi_write(reg);
    twi_write(value);

    twi_stop();
}

static uint8_t ds1307_read_register(uint8_t reg)
{
    uint8_t value;

    twi_start();

    twi_write((DS1307_ADDR << 1) | 0);
    twi_write(reg);

    twi_start();

    twi_write((DS1307_ADDR << 1) | 1);

    value = twi_read_nack();

    twi_stop();

    return value;
}

void ds1307_start_clock(void)
{
    uint8_t sec = ds1307_read_register(0x00);

    sec &= ~(1 << 7);

    ds1307_write_register(0x00, sec);
}


void ds1307_init(void)
{
    twi_init(100000UL);

    ds1307_start_clock();
}

void ds1307_get_datetime(DateTime *dt)
{
    twi_start();

    twi_write((DS1307_ADDR << 1) | 0);
    twi_write(0x00);

    twi_start();

    twi_write((DS1307_ADDR << 1) | 1);

    dt->second = bcd_to_dec(twi_read_ack() & 0x7F);
    dt->minute = bcd_to_dec(twi_read_ack());
    dt->hour   = bcd_to_dec(twi_read_nack() & 0x3F);

    twi_stop();
}