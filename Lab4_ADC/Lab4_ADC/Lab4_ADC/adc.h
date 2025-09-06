/*
 * adc.h
 *
 * Created: 9/6/2025 4:40:02 PM
 *  Author: mattp
 */ 


#ifndef ADC_H_
#define ADC_H_

void adc_init(void); // Initializes the ADC registers
uint16_t adc_read(uint8_t channel); // Reads the inputted ADC channel
uint16_t adc_convert_mv(uint16_t value); // Converts the ADC value to the analog value in mV



#endif /* ADC_H_ */