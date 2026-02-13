/* 
 * File:   newmain.c
 * Author: jeffj
 *
 * Created on December 1, 2024, 11:04 PM
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 12000000UL

void SPI_init() {
    // Set MOSI, SCK as output, SS as input
    DDRB |= (1 << PB3) | (1 << PB5) | (1 << PB2); // PB3 (MOSI), PB5 (SCK), PB2 (SS)
    // Enable SPI, Set as Master, and Clock = F_CPU/16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

void SPI_transmit(uint8_t data) {
    SPDR = data; // Load data into SPI data register
    while (!(SPSR & (1 << SPIF))); // Wait for transmission to complete
}

void ADC_init() {
    // Configure ADC
    ADMUX = (1 << REFS0);  // Reference voltage = AVcc, Left adjust ADC result
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC and set prescaler to 64
}

uint16_t ADC_read(uint8_t channel) {
    // Select the channel (ADC0-ADC7)
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); 
    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for conversion to complete
    return ADC; // Return the ADC value
}

int main(void) {
    SPI_init(); // Initialize SPI for communication
    ADC_init(); // Initialize ADC for joystick

    
    DDRB |=(1<<PB2);
    // Set direction for buttons and joystick button
    DDRB |= (1 << PB6) | (1 << PB7); // ButtonX (PB6), ButtonY (PB7) as outputs
    DDRD |= (1 << PD0) | (1 << PD1); // ButtonA (PD0), ButtonB (PD1) as outputs
    DDRB &= ~(1 << PB1); // Joystick button (PB1) as input
    DDRC &= ~(1 << PC4) & ~(1 << PC5); // Joystick VRx (PC5) and VRy (PC4) as inputs

    uint16_t x_value, y_value;
    uint8_t joystick_button, button_x, button_y, button_a, button_b;

    while (1) {
        // Read joystick X and Y values (analog input)
        x_value = ADC_read(PC5); // Read Joystick VRx (PC5)
        y_value = ADC_read(PC4); // Read Joystick VRy (PC4)
        
        // Read the state of the buttons
        joystick_button = !(PINB & (1 << PB1));  // Joystick button (PB1)
        button_x = !(PINB & (1 << PB6));        // ButtonX (PB6)
        button_y = !(PINB & (1 << PB7));        // ButtonY (PB7)
        button_a = !(PIND & (1 << PD0));        // ButtonA (PD0)
        button_b = !(PIND & (1 << PD1));        // ButtonB (PD1)

        // Send joystick and button data over SPI to the slave
        SPI_transmit((x_value >> 8) & 0xFF);  // Send the high byte of X
        SPI_transmit(x_value & 0xFF);         // Send the low byte of X
        SPI_transmit((y_value >> 8) & 0xFF);  // Send the high byte of Y
        SPI_transmit(y_value & 0xFF);         // Send the low byte of Y
        SPI_transmit(joystick_button);        // Send joystick button state
        SPI_transmit(button_x);               // Send ButtonX state
        SPI_transmit(button_y);               // Send ButtonY state
        SPI_transmit(button_a);               // Send ButtonA state
        SPI_transmit(button_b);               // Send ButtonB state

        _delay_ms(100); // Delay for stability
    }

    return 0;
}