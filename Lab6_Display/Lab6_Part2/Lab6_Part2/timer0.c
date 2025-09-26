/*
 * timer0.c
 *
 * Created: 9/25/2025 5:42:26 PM
 *  Author: mattp
 */ 

#include "common.h"
#include <avr/interrupt.h>
#include <stdbool.h>
#include "timer0.h"
#include "display.h"

extern volatile uint8_t count;
extern volatile uint8_t numbers[10];

ISR(TIMER0_COMPA_vect) {
	display_digit();
}

void timer0_init(void) {
	TCCR0A |= (1 << WGM01); // Enable CTC mode
	OCR0A = 77; // Count 10ms
	TIMSK0 |= (1 << OCIE0A); // Enables interrupt on compare match A
	TCCR0B |= (1 << CS02); // Set prescaler to 256
}