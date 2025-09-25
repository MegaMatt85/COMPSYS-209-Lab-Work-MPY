/*
 * Lab6_Prelab.c
 *
 * Created: 9/25/2025 4:39:58 PM
 * Author : mattp
 */ 

#define F_CPU 2000000UL
#include <avr/io.h>
#include <util/delay.h>


int main(void)
{
	DDRB &= ~(1 << DDB7); // Set PB7 as button input
	DDRB |= (1 << DDB0) | (1 << DDB1); // Set common cathodes of the 2 7-segment digits as output
	
	// Set digit segments as outputs
	DDRC |= (0x3F);
	DDRB |= (1 << DDB4);
	
	// Only enable second digit
	PORTB |= (1 << DDB0);
	PORTB &= ~(1 << DDB1);
    
	uint8_t count = 0;
	uint8_t numbers[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F}; // 7-seg numbers from 0 to 9
	/* 
		g = 0b0100 0000 = MSB 1 of number = (1 << 6) - when 1, turn on PB4
	*/
	
    while (1) 
    {
		// Increment count every second
		PORTC = numbers[count];
		
		// Turn on PB4 if bit 7 = 1
		if (numbers[count] & (1 << 6)) {
			PORTB |= (1 << PORTB4);
		} else {
			PORTB &= ~(1 << PORTB4);
		}
		
		count++;
		
		// Reset counter when count = 9
		if (count == 10) {
			count = 0;
		}
		
		// Wait 1 second while sampling the button input every 100ms
		for (uint8_t i = 0; i < 10; i++) {
			// Reset count if button pressed
			if (~PINB & (1 << PINB7)) {
				count = 0;
			}
			_delay_ms(100);
		}
    }
}

