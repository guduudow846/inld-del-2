#ifndef LED_H
#define LED_H

#include <stdint.h>

void led_init(void);

void green_led_on(void);
void green_led_off(void);

void red_led_on(void);
void red_led_off(void);

void blue_led_on(void);
void blue_led_off(void);

#endif