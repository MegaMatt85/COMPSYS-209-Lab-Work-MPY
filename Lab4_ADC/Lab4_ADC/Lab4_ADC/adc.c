/*
 * adc.c
 *
 * Created: 9/6/2025 4:40:11 PM
 *  Author: mattp
 */ 

#include <avr/io.h>
#include "adc.h"
#include "common.h"

const uint16_t vref_mv = 5000;
const uint16_t res = 1023;

void adc_init(void) {
	ADMUX |= (1 << REFS0) | (1 << MUX1); // Sets the Vref source to AVcc and ADC channel to ADC2
	ADCSRA |= (1 << ADEN) | (1 << ADPS2); // Enables the ADC and sets the prescaler to 16
}

uint16_t adc_read(uint8_t channel) {
	// Sets to the inputted channel
	if (channel == 1) {
		ADMUX = (ADMUX &~ (1 << MUX1)) | (1 << MUX0); // Sets input to ADC1
	} else if (channel == 2) {
		ADMUX = (ADMUX &~ (1 << MUX0)) | (1 << MUX1); // Sets input to ADC2
	} else {
		ADMUX &= ~( (1 << MUX0) | (1 << MUX1)); // Sets input to ADC0
	}
	
	ADCSRA |= (1 << ADSC); // Starts the conversion of the channel
	
	// Wait for the conversion to complete then read the ADC result
	while (ADCSRA & (1 << ADSC)) {
		;
	}
	
	return ADC;
}

uint16_t adc_convert_mv(uint16_t value) {
	// Calculate the analog voltage in mV
	uint16_t voltage_mv = vref_mv * ((float) value / res);
	return voltage_mv;
	//return (uint32_t)value * vref_mv / res;
}