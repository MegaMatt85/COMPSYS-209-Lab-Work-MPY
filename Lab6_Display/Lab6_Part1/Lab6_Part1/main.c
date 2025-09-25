/*
 * Lab6_Prelab.c
 *
 * Created: 9/25/2025 4:39:58 PM
 * Author : mattp
 */ 

#include "common.h"
#include <util/delay.h>
#include <avr/interrupt.h>
#include "timer0.h"
#include "display.h"

volatile uint8_t count = 0;
volatile uint8_t numbers[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F}; // 7-seg numbers from 0 to 9

int main(void)
{
	DDRB &= ~(1 << DDB7); // Set PB7 as button input
	DDRB |= (1 << DDB0) | (1 << DDB1); // Set common cathodes of the 2 7-segment digits as output
	
	// Set digit segments as outputs
	DDRC |= (0x3F);
	DDRB |= (1 << DDB4);
	
	timer0_init();
	sei();
	
    while (1) 
    {
		// Wait 1 second while sampling the button input every 100ms
		for (uint8_t i = 0; i < 10; i++) {
			// Reset count if button pressed
			if (~PINB & (1 << PINB7)) {
				count = 0;
			}
			_delay_ms(100);
		}
		
		increment_count();
		
    }
}

