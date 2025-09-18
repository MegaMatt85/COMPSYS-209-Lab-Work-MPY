/*
 * Lab5_Prelab.c
 *
 * Created: 9/18/2025 4:15:56 PM
 * Author : mattp
 */ 

#define F_CPU 2000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	// Set PORTB as output and PORTC & PORTD as inputs
	DDRB = 0xFF;
	DDRC = 0x00;
	DDRD = 0x00;
	
    /* Replace with your application code */
    while (1) 
    {
		// Turn on LED for 75% of 2Hz frequency (T = 0.5)
		PORTB |= (1 << PORTB5);
		_delay_ms(375);
		PORTB &= ~(1 << PORTB5);
		_delay_ms(125);
    }
}

