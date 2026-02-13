/* 
 * File:   newmain1.c
 * Author: jeffj
 *
 * Created on December 1, 2024, 11:07 PM
 */

//#include "defines.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <util/delay.h>
//#include "lcd.h"
//#include "hd44780.h"

void SPI_init() {
    // Set MOSI, SCK as output, SS as input
    DDRB = (1 << PB3) | (1 << PB5) | (1 << PB2); 
    // Enable SPI, Set as Master, and Clock = F_CPU/16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

void SPI_transmit(uint8_t data) {
    SPDR = data; // Load data into the SPI Data Register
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

//FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE); 

int main(void) {
    SPI_init(); // Initialize SPI
    ADC_init(); // Initialize ADC for joystick

    //lcd_init(); // Initialize LCD
    
    DDRB |=(1<<PB2);

    // Set the direction of the button pins and joystick button
    DDRB |= (1 << PB6) | (1 << PB7); // ButtonX (PB6) and ButtonY (PB7) as outputs
    DDRD |= (1 << PD0) | (1 << PD1); // ButtonA (PD0) and ButtonB (PD1) as outputs
    DDRB &= ~(1 << PB1); // Joystick button (PB1) as input
    DDRC &= ~(1 << PC4) & ~(1 << PC5); // Joystick VRx (PC5) and VRy (PC4) as inputs
    
    // Initialize UART for LCD communication
    UBRR0 = 12; // Baud rate set to 38.4k
//    FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE);
    
    uint16_t x_value, y_value;
    uint8_t joystick_button, button_x, button_y, button_a, button_b;

    while (1) {
        // Read the joystick X and Y values (analog input)
        x_value = ADC_read(PC5); // Read Joystick VRx (PC5)
        y_value = ADC_read(PC4); // Read Joystick VRy (PC4)
        
        // Read the state of the buttons
        joystick_button = !(PINB & (1 << PB1));  // Joystick button (PB1)
        button_x = !(PINB & (1 << PB6));        // ButtonX (PB6)
        button_y = !(PINB & (1 << PB7));        // ButtonY (PB7)
        button_a = !(PIND & (1 << PD0));        // ButtonA (PD0)
        button_b = !(PIND & (1 << PD1));        // ButtonB (PD1)

        // Send the joystick and button data over SPI to the slave
        SPI_transmit((x_value >> 8) & 0xFF);  // Send the high byte of X
        SPI_transmit(x_value & 0xFF);         // Send the low byte of X
        SPI_transmit((y_value >> 8) & 0xFF);  // Send the high byte of Y
        SPI_transmit(y_value & 0xFF);         // Send the low byte of Y
        SPI_transmit(joystick_button);        // Send the joystick button state
        SPI_transmit(button_x);               // Send ButtonX state
        SPI_transmit(button_y);               // Send ButtonY state
        SPI_transmit(button_a);               // Send ButtonA state
        SPI_transmit(button_b);               // Send ButtonB state

        // Output values to the LCD (for debugging purposes)
        _delay_ms(100); // Small delay for stability
//        fprintf(&lcd_str, "\x1b\x80 Y:%d ", y_value);
  //      fprintf(&lcd_str, "\x1b\xc0 X:%d ", x_value);
    //    if (joystick_button) {
      //      fprintf(&lcd_str, "Joystick: Pressed");
        //} else {
     //       fprintf(&lcd_str, "Joystick: Released");
       // }
        
        _delay_ms(100); // Delay for stability
    }

    return (EXIT_SUCCESS);
}