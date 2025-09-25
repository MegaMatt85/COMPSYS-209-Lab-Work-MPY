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
volatile bool digit_flag = 0; // Initial digit is LSD

ISR(TIMER0_COMPA_vect) { // Display the current digit (1st or 2nd) of count every 10ms
	// Disable both digits
	PORTB |= (1 << PORTB0);
	PORTB |= (1 << PORTB1);
	
	if (digit_flag == 0) { // Update LSD
		// Enable LSD and display LSD of count
		display_digit(count % 10);
		PORTB &= ~(1 << PORTB1);
		digit_flag = 1;
	} else { // Update MSD
		// Enable MSD and display MSD of count
		display_digit(count / 10);
		PORTB &= ~(1 << PORTB0);
		digit_flag = 0;
	}
}

void timer0_init(void) {
	TCCR0A |= (1 << WGM01); // Enable CTC mode
	OCR0A = 77; // Count 10ms
	TIMSK0 |= (1 << OCIE0A); // Enables interrupt on compare match A
	TCCR0B |= (1 << CS02); // Set prescaler to 256
}