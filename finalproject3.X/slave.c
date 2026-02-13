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


volatile uint8_t spi_received_data = 0;
volatile bool data_received = false;
// SPI initialization function for the Slave
void SPI_init(void) {
    // Set MISO as output, MOSI, SCK, and SS as input
    SPI_DDR = (1 << MISO);
    DDRB &= ~((1 << MOSI) | (1 << SCK) | (1 << SS));  // Set MOSI, SCK, SS as inputs
    // Enable SPI, set as slave, and enable SPI interrupt
    SPCR = (1 << SPE) | (1 << SPIE);
}

ISR(SPI_STC_vect) {
    spi_received_data = SPDR;  // Read received data from SPI Data Register
    data_received = true;      // Set a flag to indicate data reception
}

// Function to receive data via SPI
//uint8_t SPI_receive(void) {
   // while (!(SPSR & (1 << SPIF)));  // Wait until reception is complete
   // return SPDR;  // Return received data from SPI Data Register
//}

FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE); 

int main(void) {

    SPI_init();
    lcd_init();
    // Set LEDs as output
    DDRB |= (1 << PB6) | (1 << PB7);
    DDRD |= (1 << PD0) | (1 << PD1);

    uint8_t button_data, x_low, y_low, x_high, y_high;
    int x_value, y_value;

    while (1) {
        // Wait for the start delimiter using the interrupt
        while (!data_received);
        data_received = false;
        uint8_t start_delim_buttons = spi_received_data;
        if (start_delim_buttons != 0xA0) {
            continue;  // Ignore non-packet data
        }

        // Wait for button data
        while (!data_received);
        data_received = false;
        button_data = spi_received_data;

        // Extract button states
        bool ButtonX = (button_data >> 1) & 1;
        bool ButtonY = (button_data >> 2) & 1;
        bool ButtonA = (button_data >> 3) & 1;
        bool ButtonB = (button_data >> 4) & 1;
        bool Joystick_Button = (button_data >> 0) & 1;

        // Wait for end delimiter
        while (!data_received);
        data_received = false;
        uint8_t end_delim_buttons = spi_received_data;
        if (end_delim_buttons != 0xA1) {
            continue;  // Invalid end of packet
        }

        // Process joystick data similarly (replacing `SPI_receive` with flag-checks)
        // ...

        // Update LEDs and LCD display based on the received data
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