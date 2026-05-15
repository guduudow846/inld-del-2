#include "app.h"
#include "uart.h"
#include "keypad.h"
#include "servo.h"
#include "buzzer.h"
#include "ds1307.h"
#include "spi.h"
#include "shift_register.h"
#include "led.h"

#include <stdio.h>
#include <util/delay.h>

static void print_time(void)
{
    DateTime dt;
    ds1307_get_datetime(&dt);

    char buf[32];
    sprintf(buf, "%02d:%02d:%02d\n",
            dt.hour, dt.minute, dt.second);

    uart_write_string(buf);
}

void app_init(void)
{
    uart_init(9600);

    spi_init();
    shift_register_init();

    keypad_init();
    servo_init();
    buzzer_init();
    ds1307_init();
    led_init();

    uart_write_string("SYSTEM READY\n");
}

void app_run(void)
{
    static uint16_t idle_counter = 0;

    char key = keypad_get_key_debounced();

    /* NO key pressed → show time slowly */
    if (!key)
    {
        idle_counter++;

        if (idle_counter >= 30)
        {
            print_time();
            idle_counter = 0;
        }

        _delay_ms(100);
        return;
    }

    idle_counter = 0;

    uart_write_char(key);
    uart_write_char('\n');

    switch (key)
    {
        case '1':
            green_led_on();
            servo_open();
            break;

        case '2':
            red_led_on();
            servo_close();
            break;

        case '3':
            blue_led_on();
            buzzer_scream();
            break;

        case '4':
            green_led_off();
            red_led_off();
            blue_led_off();
            buzzer_quiet();
            shift_register_clear_bits(0xFF);
            break;

        case '5' ... '9':
            shift_register_set_bits(0x07);
            _delay_ms(150);
            shift_register_clear_bits(0x07);
            break;

        default:
            break;
    }

    print_time();
    _delay_ms(200);
}