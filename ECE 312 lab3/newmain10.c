/* 
 * File:   newmain10.c
 * Author: jeffj
 *
 * Created on November 21, 2024, 12:35 PM
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "defines.h"
#include "hd44780.h"
#include "adc.h"
#include "uart.h"

int main(void) {
    char buffer[16];  // Buffer for formatting LCD output
    uint16_t x, y;    // Joystick X and Y coordinates

    lcd_init();       // Initialize the LCD
    adc_init();       // Initialize the ADC
    uart_init(UART_BAUD); // Initialize UART with the defined baud rate

    lcd_print("Joystick Data:"); // Initial LCD message

    while (1) {
        x = adc_read(ADC_CHANNEL_X); // Read X coordinate from ADC
        y = adc_read(ADC_CHANNEL_Y); // Read Y coordinate from ADC

        // Display X and Y on LCD
        lcd_set_cursor(1, 0);  // Move to the second row
        snprintf(buffer, sizeof(buffer), "X:%4d Y:%4d", x, y);
        lcd_print("                "); // Clear previous content on the row
        lcd_set_cursor(1, 0);  // Reset cursor after clearing
        lcd_print(buffer);     // Print the formatted string to the LCD

        // Transmit X and Y via UART
        snprintf(buffer, sizeof(buffer), "X:%d Y:%d\r\n", x, y);
        uart_transmit_string(buffer);

        _delay_ms(200); // Small delay to manage update rate
    }

    return 0;
}