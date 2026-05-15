#include "led.h"
#include "shift_register.h"

/*
Q4 = RED
Q5 = GREEN
Q6 = BLUE
*/

#define RED   (1 << 4)
#define GREEN (1 << 5)
#define BLUE  (1 << 6)

static uint8_t led_state = 0;

void led_init(void)
{
    led_state = 0;
    shift_register_write(0x00);
}

void red_led_on(void)
{
    led_state |= RED;
    shift_register_write(led_state);
}

void red_led_off(void)
{
    led_state &= ~RED;
    shift_register_write(led_state);
}

void green_led_on(void)
{
    led_state |= GREEN;
    shift_register_write(led_state);
}

void green_led_off(void)
{
    led_state &= ~GREEN;
    shift_register_write(led_state);
}

void blue_led_on(void)
{
    led_state |= BLUE;
    shift_register_write(led_state);
}

void blue_led_off(void)
{
    led_state &= ~BLUE;
    shift_register_write(led_state);
}