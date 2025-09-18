/*
 * timer0.h
 *
 * Created: 9/18/2025 4:58:33 PM
 *  Author: mattp
 */ 


#ifndef TIMER0_H_
#define TIMER0_H_

void timer0_init(void); // Initialize timer0
void external_interrupt_init(void); // Initialize the external interrupts

uint8_t timer0_check_clear_compare(void); // Use polling to check when TCNT0 reaches OCR0A



#endif /* TIMER0_H_ */