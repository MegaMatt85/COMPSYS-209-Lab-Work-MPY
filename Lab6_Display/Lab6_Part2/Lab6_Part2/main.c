/*
 * Lab6_Prelab.c
 *
 * Created: 9/25/2025 4:39:58 PM
 * Author : mattp
 */ 

#include "common.h"
#include <util/delay.h>
#include <avr/interrupt.h>
#include "timer0.h"
#include "display.h"

int main(void)
{
	display_init();
	timer0_init();
	sei();
	
    while (1) 
    {
		increment_count();
		_delay_ms(400);
    }
}

