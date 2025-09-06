/*
 * adc.c
 *
 * Created: 9/6/2025 4:40:11 PM
 *  Author: mattp
 */ 
#include "adc.h"
#include <avr/io.h>

void adc_init(void) {
	ADMUX |= (1 << REFS0) | (1 << MUX0); // Sets the Vref source to AVcc and ADC channel to ADC2
	ADCSRA |= (1 << ADEN) | (1 << ADPS2); // Enables the ADC and sets the prescaler to 16
}