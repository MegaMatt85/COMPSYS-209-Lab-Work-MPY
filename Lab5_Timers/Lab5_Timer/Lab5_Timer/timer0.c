/*
 * timer0.c
 *
 * Created: 9/18/2025 4:58:22 PM
 *  Author: mattp
 */ 

#include <avr/io.h>
#include "timer0.h"


void timer0_init(void) {
	TCCR0A |= (1 << WGM01); // Enable CTC mode
	TCCR0B |= (1 << CS02); // Set the prescaler to 256
	OCR0A = 0b01001101; // Set OCR0A to 77
}

uint8_t timer0_check_clear_compare(void) {
	if (TIFR0 & (1 << OCF0A)) {
		TIFR0 = (1 << OCF0A); // Clear OCF0A flag
		return 1;
	}
	return 0;
}