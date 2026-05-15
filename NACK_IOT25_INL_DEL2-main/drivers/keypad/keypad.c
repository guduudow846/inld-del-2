#include "keypad.h"
#include "shift_register.h"
#include <avr/io.h>
#include <util/delay.h>

#define ROW1 0x01
#define ROW2 0x02
#define ROW3 0x04
#define ROW4 0x08

static const char map[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void keypad_init(void)
{
    DDRD &= ~((1<<PD7)|(1<<PD6)|(1<<PD5)|(1<<PD4));
    PORTD |=  (1<<PD7)|(1<<PD6)|(1<<PD5)|(1<<PD4);

    
    shift_register_write(ROW1 | ROW2 | ROW3 | ROW4);
}

static uint8_t col_read(void)
{
    if (!(PIND & (1<<PD7))) return 0;
    if (!(PIND & (1<<PD6))) return 1;
    if (!(PIND & (1<<PD5))) return 2;
    if (!(PIND & (1<<PD4))) return 3;
    return 0xFF;
}

static void set_rows(uint8_t value)
{
    shift_register_write(value);
}

char keypad_get_key(void)
{
    for (uint8_t r = 0; r < 4; r++)
    {
        uint8_t rows = ROW1 | ROW2 | ROW3 | ROW4;

        switch (r)
        {
            case 0: rows &= ~ROW1; break;
            case 1: rows &= ~ROW2; break;
            case 2: rows &= ~ROW3; break;
            case 3: rows &= ~ROW4; break;
        }

        set_rows(rows);
        _delay_us(5);

        uint8_t c = col_read();
        if (c != 0xFF)
            return map[r][c];
    }

    return 0;
}

char keypad_get_key_debounced(void)
{
    char k = keypad_get_key();

    if (!k) return 0;

    _delay_ms(35);   // stabil debounce (viktigt i Wokwi)

    if (k == keypad_get_key())
    {
        while (keypad_get_key()); // vänta på release
        return k;
    }

    return 0;
}