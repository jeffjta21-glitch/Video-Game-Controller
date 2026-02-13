#include "defines.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"
#include "hd44780.h"

#define SPI_DDR DDRB
#define SS      PINB2
#define MOSI    PINB3
#define MISO    PINB4
#define SCK     PINB5

// SPI initialization function for the Slave
void SPI_init(void) {
    // Set MISO as output, MOSI, SCK, and SS as input
    SPI_DDR = (1 << MISO);
    DDRB &= ~((1 << MOSI) | (1 << SCK) | (1 << SS));  // Set MOSI, SCK, SS as inputs
    // Enable SPI and set as slave
    SPCR = (1 << SPE);
}

// Function to receive data via SPI
uint8_t SPI_receive(void) {
    while (!(SPSR & (1 << SPIF)));  // Wait until reception is complete
    return SPDR;  // Return received data from SPI Data Register
}

FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE); 

int main(void) {
    // Initialize SPI
    SPI_init();
    lcd_init();
    // Set PB6 as output to control an LED for ButtonX
    DDRB |= (1 << PB6) | (1 << PB7);  // Set PB6, PB7 as outputs for LEDs
    DDRD |= (1 << PD0) | (1 << PD1);  // Set PD0, PD1 as outputs for LEDs
    
    uint8_t button_data, x_low, y_low, x_high, y_high;
    int x_value, y_value;

    while (1) {
        
        // Wait for the start delimiter
        uint8_t start_delim_buttons = SPI_receive();
        if (start_delim_buttons != 0xA0) {
            continue;  // Ignore non-packet data
        }
        
        button_data = SPI_receive();
        
        bool ButtonX = (button_data >> 1) & 1;
        bool ButtonY = (button_data >> 2) & 1;
        bool ButtonA = (button_data >> 3) & 1;
        bool ButtonB = (button_data >> 4) & 1;
        bool Joystick_Button = (button_data >> 0) & 1;
        
        // Check for the end delimiter
        uint8_t end_delim_buttons = SPI_receive();
        if (end_delim_buttons != 0xA1) {
            continue;  // Invalid end of packet
        }
        
        uint8_t start_delim_x = SPI_receive();
        if (start_delim_x != 0xA2) {
            continue;  // Ignore non-packet data
        }
        
        x_low = SPI_receive();  // Lower 8 bits of joystick X
        x_high = SPI_receive(); // Upper 2 bits of joystick X

        x_value = (x_high << 8) | x_low;  // Correct Joystick X value
        
        // Check for the end delimiter
        uint8_t end_delim_x = SPI_receive();
        if (end_delim_x != 0xA3) {
            continue;  // Invalid end of packet
        }
        
         
        uint8_t start_delim_y = SPI_receive();
        if (start_delim_y != 0xA4) {
            continue;  // Ignore non-packet data
        }

        y_low = SPI_receive();  // Lower 8 bits of joystick Y
        y_high = SPI_receive(); // Upper 2 bits of joystick Y
        
        y_value = (y_high << 8) | y_low;  // Correct Joystick Y value
        
        // Check for the end delimiter
        uint8_t end_delim_y = SPI_receive();
        if (end_delim_y != 0xA5) {
            continue;  // Invalid end of packet
        }
        
        _delay_ms(100);
        fprintf(&lcd_str, "\x1b\x80 X:%d Y:%d   ", x_value, y_value);
        if (Joystick_Button) {
            fprintf(&lcd_str, "\x1b\xc0 Released ");
        } else {
            fprintf(&lcd_str, "\x1b\xc0 Pressed  ");
        }
        
        if (ButtonX) {
        	PORTB &= ~(1 << PB6); // Turn on LED
    	} else {
        	PORTB |= (1 << PB6); // Turn off LED
    	}
   	 
    	if (ButtonY) {
        	PORTB &= ~(1 << PB7); // Turn on LED
    	} else {
        	PORTB |= (1 << PB7); // Turn off LED
    	}
   	 
    	if (ButtonA) {
        	PORTD &= ~(1 << PD0); // Turn on LED
    	} else {
        	PORTD |= (1 << PD0); // Turn off LED
    	}
   	 
    	if (ButtonB) {
        	PORTD &= ~(1 << PD1); // Turn on LED
    	} else {
        	PORTD |= (1 << PD1); // Turn off LED
    	}
        
        _delay_ms(100);
    }

    return 0;
}