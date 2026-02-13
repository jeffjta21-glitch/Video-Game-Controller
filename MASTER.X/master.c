/* 
 * File:   master.c
 * Author: jeffj
 *
 * Created on December 1, 2024, 9:27 PM
 */

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

void SPI_init() {
    // Set MOSI, SCK as output
    DDRB = (1 << PB3) | (1 << PB5) | (1 << PB2); 
    // Enable SPI, Set as Master, and Clock = F_CPU/16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

void SPI_transmit(uint8_t data) {
    SPDR = data; // Load data into the SPI Data Register
    while (!(SPSR & (1 << SPIF))); // Wait for transmission to complete
}

uint16_t read_joystick(uint8_t channel) {
    // Select channel for joystick ADC (X or Y)
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    ADCSRA |= (1 << ADSC); // Start ADC conversion
    while (ADCSRA & (1 << ADSC)); // Wait for ADC conversion to finish
    return ADC;
}

uint8_t read_button() {
    return !(PINB & (1 << PB7)); // Read PB1 (button)
}
uint8_t read_button2() {
    return !(PINB & (1 << PB6)); // Read PB1 (button)
}



int main(void) {
    // Initialize SPI and ADC
    SPI_init();

    // Configure ADC
    ADMUX = (1 << REFS0); // Use AVCC as reference
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC with prescaler

    // Configure PB1 as input (button) and other ports as needed
    DDRB &= ~(1 << PB7);
    PORTB |= (1 << PB7); // Enable pull-up resistor for PB7

    uint16_t x_value, y_value;
    uint8_t button_state;

    while (1) {
        // Read joystick and button
        x_value = read_joystick(1); // Read X-axis
        y_value = read_joystick(2); // Read Y-axis
        button_state = read_button(); // Read button state

        // Send data over SPI to the slave
        SPI_transmit((uint8_t)(x_value >> 8));  // Send high byte of x_value
        SPI_transmit((uint8_t)(x_value & 0xFF)); // Send low byte of x_value
        SPI_transmit((uint8_t)(y_value >> 8));  // Send high byte of y_value
        SPI_transmit((uint8_t)(y_value & 0xFF)); // Send low byte of y_value
        SPI_transmit(button_state); // Send button state

        _delay_ms(100); // Delay for stability
    }

    return 0;
} 

