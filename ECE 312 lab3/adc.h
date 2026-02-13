/* 
 * File:   adc.h
 * Author: jeffj
 *
 * Created on November 21, 2024, 12:34 PM
 */

#ifndef ADC_H
#define ADC_H

#include <avr/io.h>

// Function Prototypes
void adc_init(void);
uint16_t adc_read(uint8_t channel);

#define ipin PINC
#define iport PORTC

void ADC_Init();
int ADC_Read(char);

#endif // ADC_H
