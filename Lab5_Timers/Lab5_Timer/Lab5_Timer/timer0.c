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
#include "uart.h"
#include <stdbool.h>

volatile uint8_t count = 0;
volatile bool started = 0;
volatile uint8_t period =  0;

ISR(INT0_vect) {
	// Stop counting if already started counting
	if (started) { // Calculate and transmit frequency
		period = TCNT0;
		TCCR0B &= ~((1 << CS02) | (1 << CS01) | (1 << CS00)); // Set the prescaler bits to 000 to stop the timer
		//EICRA |= (1 << ISC00); // Set INT0 interrupt on rising edge of INT0
		uart_transmit_f(period);
		period = 0;
		TCNT0 = 0;
		started = 0;
	} else { // Start counting if not counting already
		TCCR0B |= (1 << CS01) | (1 << CS00); // Set the prescaler to 256 to start the timer
		//EICRA &= ~(1 << ISC00); // Set INT0 interrupt on falling edge of INT0
		TCNT0 = 0;
		started = 1;
	}
}

ISR(TIMER0_COMPA_vect) { // toggle LED every 10 output compare match A matches (every 100ms)
	count += 10;
	if (count == 100) {
		led_toggle();
		count = 0;
	}
}

void timer0_init(void) {
	TCCR0A |= (1 << WGM01); // Enable CTC mode
	OCR0A = 0b01001101; // Set OCR0A to 77
	TIMSK0 |= (1 << OCIE0A); // Enables interrupt on compare match A
}

void external_interrupt_init(void) {
	EIMSK |= (1 << INT0); // Enable INT0 interrupt
	//EICRA |= (1 << ISC01) | (1 << ISC00); // Set interrupt on rising edge of INT0
	EICRA |= (1 << ISC00);
}

uint8_t timer0_check_clear_compare(void) {
	if (TIFR0 & (1 << OCF0A)) {
		TIFR0 = (1 << OCF0A); // Clear OCF0A flag
		return 1;
	}
	return 0;
}