/*
 * uart.h
 *
 * Created: 8/26/2025 2:20:59 AM
 *  Author: mattp
 */ 


#ifndef UART_H_
#define UART_H_
#include <avr/io.h>

void uart_init(uint16_t ubrr); // Initializes the UART registers
void uart_transmit_num(uint16_t data); // Transmits a multiple digit number
void uart_transmit_char(char data); // Transmits a single character
void extract_digits(uint16_t data, uint8_t data_array[], uint8_t i, uint8_t *index); // Extracts the digits of a number into an array
void uart_transmit_f(uint8_t count); // Calculate frequency from period and transmit it



#endif /* UART_H_ */