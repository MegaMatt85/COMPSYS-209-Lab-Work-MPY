/*
 * Lab5_Timer.c
 *
 * Created: 9/18/2025 4:56:24 PM
 * Author : mattp
 */ 

#include "common.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer0.h"
#include "led.h"
#include "uart.h"

volatile uint8_t period =  0;

int main(void)
{
	DDRB |= (1 << DDB5); // Set PB5 as output for the LED
	uart_init(9600);
	timer0_init();
	external_interrupt_init();
	sei();
	
    while (1) 
    {
		// Transmits the frequency of the signal
		uart_transmit_f(period);
    }
}

