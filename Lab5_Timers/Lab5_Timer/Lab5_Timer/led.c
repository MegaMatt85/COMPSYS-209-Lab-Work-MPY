/*
 * led.c
 *
 * Created: 9/18/2025 4:59:17 PM
 *  Author: mattp
 */ 

#include "common.h"
#include <avr/io.h>
#include "led.h"

void led_toggle(void) {
	PINB |= (1 << PINB5);
}