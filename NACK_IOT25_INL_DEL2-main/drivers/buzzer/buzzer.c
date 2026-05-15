#include <avr/io.h>

#define BUZZER_PIN PD3

void buzzer_init(void)
{
    DDRD |= (1 << BUZZER_PIN);

    // Timer2 CTC
    TCCR2A = (1 << WGM21);
    OCR2A = 141;
}

void buzzer_scream(void)
{
    TCCR2A |= (1 << COM2B0);
    TCCR2B = (1 << CS22) | (1 << CS20);
}

void buzzer_quiet(void)
{
    TCCR2A &= ~(1 << COM2B0);
    TCCR2B = 0;
    PORTD &= ~(1 << BUZZER_PIN);
}