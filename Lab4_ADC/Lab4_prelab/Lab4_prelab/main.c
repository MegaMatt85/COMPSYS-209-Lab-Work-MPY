/*
 * Lab4_prelab.c
 *
 * Created: 9/1/2025 1:42:16 PM
 * Author : mattp
 */ 
#define F_CPU 2000000UL
#include <avr/io.h>
#include <util/delay.h>


int main(void)
{
	// Set PORTB as output and PORTC and PORTD as input
	DDRB = 0xFF;
	DDRB &= ~(1 << DDB7);
	DDRD = 0x00;
	DDRC = 0x00;
	DDRC |= (1 << DDC3);
    /* Replace with your application code */
    while (1) 
    {
		/*PORTB |= (1 << PORTB5);
		PORTC |= (1<< PORTC3);
		_delay_ms(500);
		PORTB &=  ~(1 << PORTB5);
		PORTC &= ~(1<< PORTC3);
		_delay_ms(500);*/
		if (~PINB & (1 << PINB7)) {
			PORTB |=  (1 << PORTB5);
		} else {
			PORTB &=  ~(1 << PORTB5);
		}
    }
}

