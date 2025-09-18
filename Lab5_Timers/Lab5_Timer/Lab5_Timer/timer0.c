/*
 * timer0.c
 *
 * Created: 9/18/2025 4:58:22 PM
 *  Author: mattp
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer0.h"
#include "led.h"

volatile uint8_t count = 0;

ISR(TIMER0_COMPA_vect) { // toggle LED every 10 output compare match A matches (every 100ms)
	count += 10;
	if (count == 100) {
		led_toggle();
		count = 0;
	}
}

void timer0_init(void) {
	TCCR0A |= (1 << WGM01); // Enable CTC mode
	TCCR0B |= (1 << CS02); // Set the prescaler to 256
	OCR0A = 0b01001101; // Set OCR0A to 77
	TIMSK0 |= (1 << OCIE0A); // Enables interrupt on compare match A
}

uint8_t timer0_check_clear_compare(void) {
	if (TIFR0 & (1 << OCF0A)) {
		TIFR0 = (1 << OCF0A); // Clear OCF0A flag
		return 1;
	}
	return 0;
}