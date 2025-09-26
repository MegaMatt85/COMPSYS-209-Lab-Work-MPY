/*
 * display.c
 *
 * Created: 9/25/2025 6:14:11 PM
 *  Author: mattp
 */ 

#include "display.h"
#include "common.h"
#include <avr/interrupt.h>
#include <stdbool.h>

const uint8_t numbers[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F}; // 7-seg numbers from 0 to 9
volatile uint16_t count = 0;
static volatile uint8_t disp_digits[4] = {0, 0, 0, 0}; // Individualized digits of count
static volatile uint8_t disp_position = 0; // The display digit to output to

void display_init(void) {
	DDRC |= (1 << DDC3) | (1 << DDC4) | (1 << DDC5); // Set SH_CP, SH_DS, and SH_ST as output
	DDRD |= (1 << DDD4) | (1 << DDD5) | (1 << DDD6) | (1 << DDD7); // Set Ds1, Ds2, Ds3, and Ds4 as output
}

void extract_digits(uint16_t data, uint8_t i, uint8_t *index) {
	// Extract each digit of the inputted number into an array
	uint16_t division = data / 10;
	uint8_t digit = data % 10;
	if (division == 0) {
		disp_digits[i] = digit;
		*index = i;
		return;
	}
	
	extract_digits(division, i+1, index);
	disp_digits[i] = digit;
}

void seperate_and_load_digits(uint16_t number/*, uint8_t decimal_pos*/) {
	/*for (uint8_t i = 0; i < 4; i++) {
		disp_digits[3-i] = number % 10;
		number /= 10;
	}*/
	//Extract the digits of count into disp_digits (in reverse order)
	uint8_t index = 0;
	extract_digits(count, 0, &index);
}

void display_digit(void) {
	PORTC &= ~((1 << PORTC3) | (1 << PORTC5)); // Set SH_DS and SH_CP pin outputs to 0
	PORTD |= (0x0F << 4); // Turn off all digit outputs
	
	PORTD &= ~((1 << PORTD4) << disp_position); // Enable the digit corresponding to disp_position
	uint8_t digit = disp_digits[3-disp_position];
	
	// Add each bit to SH_DS of the digit sequentially from the MSB| 
	for (uint8_t i = 0; i < 8; i++) {
		if (numbers[digit] & (1 << (7-i))) { // bit = 1 if i-th bit from MSB is 1 or bit = 0 if i-th bit from MSB is 0
			PORTC |= (1 << PORTC4);
		} else {
			PORTC &= ~(1 << PORTC4);
		}
		
		// Shift in the bit
		PINC = (1 << PINC3);
		PINC = (1 << PINC3);
	}
	
	// latch the output
	PINC = (1 << PINC5);
	PINC = (1 << PINC5);
	
	// Go to next digit position
	disp_position++;
	if (disp_position == 4) {
		disp_position = 0;
	}
}

void increment_count(void) {
	seperate_and_load_digits(count);
	count++;
	
	// Reset counter when count > 99
	if (count == 10000) {
		count = 0;
	}
}