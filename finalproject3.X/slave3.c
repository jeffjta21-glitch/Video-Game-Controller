#include "defines.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "lcd.h"
#include "hd44780.h"

#define SPI_DDR DDRB
#define SS      PINB2
#define MOSI    PINB3
#define MISO    PINB4
#define SCK     PINB5

volatile uint8_t spi_received_data = 0;
volatile bool data_received = false;

void SPI_init(void) {
    // Set MISO as output, MOSI, SCK, and SS as input
    SPI_DDR = (1 << MISO);
    DDRB &= ~((1 << MOSI) | (1 << SCK) | (1 << SS)); // Set MOSI, SCK, SS as inputs
    // Enable SPI, set as slave, and enable SPI interrupt
    SPCR = (1 << SPE) | (1 << SPIE);
    sei(); // Enable global interrupts
}

ISR(SPI_STC_vect) {
    spi_received_data = SPDR; // Read received data from SPI Data Register
    data_received = true;    // Set a flag to indicate data reception
}

uint8_t wait_for_data(void) {
    while (!data_received); // Wait until data is received
    data_received = false;  // Clear the flag
    return spi_received_data;
}

FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void) {
    SPI_init();
    lcd_init();
    // Set LEDs as output
    DDRB |= (1 << PB6) | (1 << PB7); // Set PB6, PB7 as outputs for LEDs
    DDRD |= (1 << PD0) | (1 << PD1); // Set PD0, PD1 as outputs for LEDs

    uint8_t button_data, x_low, y_low, x_high, y_high;
    int x_value = 0, y_value = 0;

    while (1) {
        // Wait for the start delimiter
        uint8_t start_delim_buttons = wait_for_data();
        if (start_delim_buttons != 0xA0) {
            continue; // Ignore non-packet data
        }

        // Receive button data
        button_data = wait_for_data();

        // Extract button states
        bool ButtonX = (button_data >> 1) & 1;
        bool ButtonY = (button_data >> 2) & 1;
        bool ButtonA = (button_data >> 3) & 1;
        bool ButtonB = (button_data >> 4) & 1;
        bool Joystick_Button = (button_data >> 0) & 1;

        // Check for the end delimiter
        uint8_t end_delim_buttons = wait_for_data();
        if (end_delim_buttons != 0xA1) {
            continue; // Invalid end of packet
        }

        // Process X joystick data
        uint8_t start_delim_x = wait_for_data();
        if (start_delim_x != 0xA2) {
            continue; // Ignore non-packet data
        }

        x_low = wait_for_data();  // Lower 8 bits of joystick X
        x_high = wait_for_data(); // Upper 2 bits of joystick X
        x_value = (x_high << 8) | x_low; // Calculate Joystick X value

        uint8_t end_delim_x = wait_for_data();
        if (end_delim_x != 0xA3) {
            continue; // Invalid end of packet
        }

        // Process Y joystick data
        uint8_t start_delim_y = wait_for_data();
        if (start_delim_y != 0xA4) {
            continue; // Ignore non-packet data
        }

        y_low = wait_for_data();  // Lower 8 bits of joystick Y
        y_high = wait_for_data(); // Upper 2 bits of joystick Y
        y_value = (y_high << 8) | y_low; // Calculate Joystick Y value

        uint8_t end_delim_y = wait_for_data();
        if (end_delim_y != 0xA5) {
            continue; // Invalid end of packet
        }

        // Update LEDs and LCD display
        if (ButtonX) PORTB &= ~(1 << PB6); else PORTB |= (1 << PB6);
        if (ButtonY) PORTB &= ~(1 << PB7); else PORTB |= (1 << PB7);
        if (ButtonA) PORTD &= ~(1 << PD0); else PORTD |= (1 << PD0);
        if (ButtonB) PORTD &= ~(1 << PD1); else PORTD |= (1 << PD1);

        fprintf(&lcd_str, "\x1b\x80 X:%d Y:%d   ", x_value, y_value);
        if (Joystick_Button) {
            fprintf(&lcd_str, "\x1b\xc0 Released ");
        } else {
            fprintf(&lcd_str, "\x1b\xc0 Pressed  ");
        }

        _delay_ms(100);
    }

    return 0;
}