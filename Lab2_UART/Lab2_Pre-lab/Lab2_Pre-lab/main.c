/*
 * Lab2_Pre-lab.c
 *
 * Created: 7/31/2025 5:59:35 PM
 * Author : mattp
 */ 

#include <avr/io.h>


int main(void)
{
	uint16_t primeNumbers[62];
	uint16_t number = 2;
	uint8_t is_prime;
	uint8_t i = 0;
	
	while (number <= 300) {
		is_prime = 1;
		for (uint16_t factor = 2; factor < number; factor++) {
			if (number % factor == 0) {
				is_prime = 0;
				break;
			}
		}
		
		if (is_prime == 1) {
			primeNumbers[i] = number;
			i++;
		}
		
		number++;
	}
	
    /* Replace with your application code */
    while (1) 
    {	
    }
}

