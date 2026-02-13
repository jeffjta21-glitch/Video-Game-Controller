/* 
 * File:   newmain1.c
 * Author: jeffj
 *
 * Created on December 1, 2024, 9:51 PM
 */

/* 
 * File:   main.c
 * Author: Muhammad Shaaf
 * ID:1735418
 *
 * Created on October 28, 2024, 3:11 PM
 */

#include "defines.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"
#include "hd44780.h"

void SPI_init() {
    // Set MOSI, SCK as output
    DDRB = (1 << PB3) | (1 << PB5) | (1 << PB2); 
    // Enable SPI, Set as Master, and Clock = F_CPU/16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

uint8_t SPI_receive(void) {
    while (!(SPSR & (1 << SPIF))); // Wait for reception complete
    return SPDR; // Return received data from SPI Data Register
}

FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE); 

int main(void){   
    
    SPI_init();
    lcd_init();
    
    uint16_t x_value, y_value;
    uint8_t Joystick_Button, ButtonX, ButtonY, ButtonA, ButtonB;
    
    DDRB |= (1 << PB6);
    DDRB |= (1 << PB7);
    DDRD |= (1 << PD0);
    DDRD |= (1 << PD1);

    UBRR0 = 12; // Baud rate set to 38.4k

    
    while (1)
    {
        
        x_value = (SPI_receive() << 8);  // Get high byte of x_value
        x_value |= SPI_receive();        // Get low byte of x_value
        y_value = (SPI_receive() << 8);  // Get high byte of y_value
        y_value |= SPI_receive();        // Get low byte of y_value
        Joystick_Button = SPI_receive();    // Get button state
        ButtonX = SPI_receive();
        ButtonY = SPI_receive();
        ButtonA = SPI_receive();
        ButtonB = SPI_receive();
        
        if (ButtonX) {
            PORTB |= (1 << PB6); // Turn on LED
        } else {
            PORTB &= ~(1 << PB6); // Turn off LED
        }
        
        if (ButtonY) {
            PORTB |= (1 << PB7); // Turn on LED
        } else {
            PORTB &= ~(1 << PB7); // Turn off LED
        }
        
        if (ButtonA) {
            PORTB |= (1 << PB0); // Turn on LED
        } else {
            PORTB &= ~(1 << PB0); // Turn off LED
        }
        
        if (ButtonB) {
            PORTB |= (1 << PB1); // Turn on LED
        } else {
            PORTB &= ~(1 << PB1); // Turn off LED
        }
        
        // Output values to the LCD
        _delay_ms(100);
        fprintf(&lcd_str, "\x1b\x80 Y:%d ", y_value);
        fprintf(&lcd_str, "\x1b\xc0 X:%d ", x_value);
        if (Joystick_Button) {
            fprintf(&lcd_str, " Pressed ");
        } else {
            fprintf(&lcd_str, " Released");
        }

    }

    return (EXIT_SUCCESS);
}
