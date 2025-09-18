/*
 * Lab5_Timer.c
 *
 * Created: 9/18/2025 4:56:24 PM
 * Author : mattp
 */ 

#define F_CPU 2000000UL

#include <avr/io.h>
#include "timer0.h"
#include "led.h"

int main(void)
{
	DDRB |= (1 << DDB5); // Set PB5 as output for the LED
	timer0_init();
	
    while (1) 
    {
		if (timer0_check_clear_compare()) {
			led_toggle();
		}
    }
}

