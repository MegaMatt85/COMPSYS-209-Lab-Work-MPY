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
	adc_init();
	uart_init(BAUD);
	
    /* Replace with your application code */
    while (1) 
    {
		uint16_t count = adc_read(2);
		uint16_t voltage_mv = adc_convert_mv(count);
		uart_transmit_num(voltage_mv);
		uart_transmit_char(',');
		uart_transmit_char(' ');
		_delay_ms(500);
    }
}

