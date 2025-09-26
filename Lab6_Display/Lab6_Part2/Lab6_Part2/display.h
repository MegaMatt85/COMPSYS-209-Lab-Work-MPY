/*
 * display.h
 *
 * Created: 9/25/2025 6:14:03 PM
 *  Author: mattp
 */ 


#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <stdint.h>

void display_init(void); // Sets the I/O pins for the display
void display_digit(void); // Displays the inputted digit
void increment_count(void); // Increments the counter
void extract_digits(uint16_t data, uint8_t i, uint8_t *index); // Extracts the digits of a number into an array (in reverse order)
void seperate_and_load_digits(uint16_t number/*, uint8_t decimal_pos*/); // Extract digits of count into disp_digits

#endif /* DISPLAY_H_ */