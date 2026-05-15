#include <avr/io.h>

#define SERVO_MIN 2000
#define SERVO_MAX 4000

void servo_init(void)
{
    DDRB |= (1 << PB1);

    TCCR1A = (1 << WGM11) | (1 << COM1A1);
    TCCR1B = (1 << WGM12) | (1 << WGM13) | (1 << CS11);

    ICR1 = 40000;
}

static void servo_set(uint16_t value)
{
    OCR1A = value;
}

void servo_open(void)
{
    servo_set(SERVO_MIN);
}

void servo_close(void)
{
    servo_set(SERVO_MAX);
}