/*
 * uart.c
 *
 * Created: 8/26/2025 2:20:10 AM
 *  Author: mattp
 */ 

#define F_CPU 2000000UL

#include "uart.h"
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// This function configures the UART to enable transmit, set baud rate, character size of 8, and no parity bit
void uart_init(uint16_t baud) {
	UCSR0B |= (1 << TXEN0); // Enable the UART to transmit
	uint16_t ubrr = F_CPU/16/baud - 1;
	UBRR0 = ubrr;
}

// Transmits and individual character through the UART
void uart_transmit_char(char data) {
	// Only transmits the character when the UDR0 register is empty
	while ((UCSR0A & (1 << UDRE0)) == 0) {
		;
	}
	UDR0 = data;
}

void uart_transmit_num(uint16_t data) {
	// Extracts the data into individual digits
	uint8_t data_array[20];
	uint8_t index = 0;
	extract_digits(data, data_array, 0, &index);
	
	// Send each digit, 1 at a time
	while (index >= 0) {
		uart_transmit_char(data_array[index] + 48);
		if (index == 0) { // To prevent overflow
			break;
		}
		index--;
	}
}

void extract_digits(uint16_t data, uint8_t data_array[], uint8_t i, uint8_t *index) {
	// Extract each digit of the inputted number into an array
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

void uart_transmit_f(uint8_t count) {
	uint16_t half_period_us = count * 128; // Period of Timer0 is 128us
	uint16_t frequency_Hz = (500000 / half_period_us);
	uart_transmit_num(frequency_Hz);
	uart_transmit_char('\r');
	uart_transmit_char('\n');
}