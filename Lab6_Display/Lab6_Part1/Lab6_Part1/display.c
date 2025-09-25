/*
 * display.c
 *
 * Created: 9/25/2025 6:14:11 PM
 *  Author: mattp
 */ 
#include "display.h"
#include "common.h"
#include <avr/interrupt.h>

extern volatile uint8_t numbers[10];
extern volatile uint8_t count;

void display_digit(uint8_t digit) {
	// Increment count every second
	PORTC = numbers[digit];
	
	// Turn on PB4 if bit 7 = 1
	if (numbers[digit] & (1 << 6)) {
		PORTB |= (1 << PORTB4);
		} else {
		PORTB &= ~(1 << PORTB4);
	}
}

void increment_count(void) {
	count++;
	
	// Reset counter when count > 99
	if (count == 100) {
		count = 0;
	}
}