/*
 * Lab2.c
 *
 * Created: 7/31/2025 5:59:35 PM
 * Author : mattp
 */ 

#include <avr/io.h>
#include <util/delay.h>

void usart_init(uint16_t ubrr); // Initializes the UART registers
void usart_transmit(uint16_t data); // Transmits a single number

int main(void)
{
	uint16_t primeNumbers[62];
	uint16_t number = 2;
	uint8_t is_prime;
	uint8_t i = 0;
	
	while (number <= 300) {
		is_prime = 1;
		for (uint16_t factor = 2; factor < number; factor++) {
			if (number % factor == 0) {
				is_prime = 0;
				break;
			}
		}
		
		if (is_prime == 1) {
			primeNumbers[i] = number;
			i++;
		}
		
		number++;
	}
	
	usart_init(12);
	
    /* Replace with your application code */
    while (1) 
    {	
		usart_transmit(345);
		_delay_ms(500);
    }
}

void usart_init(uint16_t ubrr) {
	UCSR0B |= (1 << TXEN0);
	UBRR0 = ubrr;
}

void usart_transmit(uint16_t data) {
	// Only send data once the last piece of data has been sent
	if (UCSR0A & (1 << UDRE0)) {
		UDR0 = data;
	}
}
