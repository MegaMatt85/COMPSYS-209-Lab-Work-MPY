/*
 * Lab2.c
 *
 * Created: 7/31/2025 5:59:35 PM
 * Author : mattp
 */ 

#define F_CPU 2000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>

void usart_init(uint16_t ubrr); // Initializes the UART registers
void usart_transmit(uint16_t data); // Transmits a single number
void usart_transmit_char(char data); // Transmits a single character
void extract_digits(uint16_t data, uint8_t data_array[], uint8_t i, uint8_t *index); // Extracts the digits of a number into an array

uint16_t primeNumbers[62];

int main(void)
{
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
		for (uint8_t i = 0; i < 62; i++) {
			usart_transmit(primeNumbers[i]);
			usart_transmit_char(',');
			usart_transmit_char(' ');
			_delay_ms(500);
		}
		//usart_transmit(primeNumbers[61]); // Not outputting ,
		//_delay_ms(500);
    }
}

void usart_init(uint16_t ubrr) {
	UCSR0B |= (1 << TXEN0);
	UBRR0 = ubrr;
}

void usart_transmit(uint16_t data) {
	// Extracts the data into individual digits
	uint8_t data_array[10];
	uint8_t index = 0;
	extract_digits(data, data_array, 0, &index);
	while (index >= 0) {
		// Only send data once the last piece of data has been sent
		if (UCSR0A & (1 << UDRE0)) {
			UDR0 = data_array[index] + 48;
			if (index == 0) {
				break;
			}
			index--;
		}
	}
}

void usart_transmit_char(char data) {
	bool sent = 0;
	while (!sent) {
		if (UCSR0A & (1 << UDRE0)) {
			UDR0 = data;
			sent = 1;
		}
	}
}

void extract_digits(uint16_t data, uint8_t data_array[], uint8_t i, uint8_t *index) {
	uint16_t division = data / 10;
	uint8_t digit = data % 10;
	if (division == 0) {
		data_array[i] = digit;
		*index = i;
		return;
	}
	
	extract_digits(division, data_array, i+1, index);
	data_array[i] = digit;
}
