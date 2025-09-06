/*
 * Lab4_ADC.c
 *
 * Created: 9/6/2025 4:39:44 PM
 * Author : mattp
 */ 

#include "common.h"
#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"
#include "uart.h"

#define BAUD 9600

int main(void)
{
	// initialize ADC and UART
	adc_init();
	uart_init(BAUD);
	
	uint8_t channel = 0; // Set to ADC0 to initially read from
	uint16_t count;
	uint16_t voltage_mv;
	
	// Arrays to store ADC values
	uint8_t channel_0[40];
	uint8_t channel_1[40];
	uint8_t index_0 = 0;
	uint8_t index_1 = 0;
    
    while (1) 
    {
		// Read ADC values into the arrays, alternating between ADC0 and ADC1
		for (uint8_t i = 1; i < 80; i++) {
			count = adc_read(channel);
			voltage_mv = adc_convert_mv(count);
			if (channel == 0) { // Read from ADC0
				channel_0[index_0] = voltage_mv;
				index_0++;
				channel = 1;
			} else { // Read from ADC1
				channel_1[index_1] = voltage_mv;
				index_1++;
				channel = 0;
			}
		}
		
		// Transmit each value read from ADC0
		for (uint8_t i = 1; i < 40; i++) {
			uart_transmit_char('0');
			uart_transmit_char(':');
			uart_transmit_num(channel_0[i]);
			uart_transmit_char(',');
			_delay_ms(100);
		}
		
		// Transmit each value read from ADC1
		for (uint8_t i = 1; i < 40; i++) {
			uart_transmit_char('1');
			uart_transmit_char(':');
			uart_transmit_num(channel_1[i]);
			uart_transmit_char(',');
			_delay_ms(100);
		}
    }
}

