/* 
 * File:   lab3.c
 * Author: jeffj
 *
 * Created on December 1, 2024, 9:32 PM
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

void USART_Transmit(unsigned char data)
{
    while (!(UCSR0A & (1 << UDRE0)));  

    UDR0 = data; 
}

unsigned char USART_Recieve(void)
{
        while (!(UCSR0A & (1 << RXC0))); 
        
        return UDR0;
}

FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE); 

int main(void){   
    MCUCR &= ~(1<<PUD); //Enable Pull-up 
    DDRB &= ~(1<<PB2); // Make PB2 an input.
    PORTB |= (1<<PB2); 
    DDRB |= (1<<PB3); // Make PC0 an output.
    
    if (!(PINB & (1 << PB2))) {
       PORTB |= (1 << PB3); // Turn on PB3.
    }
    else {
        PORTB &= ~(1 << PB3); // Turn off PB3
    }
    uint16_t x_value, y_value;
    uint8_t button_state;
    
    // Configure the analog joystick pins as inputs
    DDRC &= ~(1 << DDC1);  // X-axis
    DDRC &= ~(1 << DDC2);  // Y-axis
    PORTB |= (1 << PB1);  // Enable pull-up for button
    DDRB &= ~(1 << DDB1); // button
    
    lcd_init();
    
    DIDR0 = (1 << ADC0D) | (1 << ADC1D) | (1 << ADC2D) | (1 << ADC3D) | (1 << ADC4D) | (1 << ADC5D);

    ADMUX = (1 << REFS0);
    
    // Enable ADC, and set prescaler to 64 (with an 8 MHz system clock, which gives a 125 kHz ADC clock)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);
    
    UBRR0 = 12; // Baud rate set to 38.4k
    
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
    
    while (1)
    {
        
       if (!(PINB & (1 << PB2))) {
            PORTB |= (1 << PB3); 
        } else {
            PORTB &= ~(1 << PB3); 
        }  
        
        //Read the X and Y values
        ADMUX = (ADMUX & 0xF0) | (2 & 0x0F);
        ADCSRA |= (1 << ADSC);
        while (ADCSRA & (1 << ADSC));
        x_value = ADC;

        ADMUX = (ADMUX & 0xF0) | (1 & 0x0F);
        ADCSRA |= (1 << ADSC);
        while (ADCSRA & (1 << ADSC));
        y_value = ADC;
        
        // Reads the button value, 1 if button pressed, 0 if not pressed
        button_state = !(PINB & (1 << PB1)); 
        
        // Output values to the LCD
        _delay_ms(100);
        fprintf(&lcd_str, "\x1b\x80 Y:%d ", y_value);
        fprintf(&lcd_str, "\x1b\xc0 X:%d ", x_value);
        if (button_state) {
            fprintf(&lcd_str, " Pressed ");
        } else {
            fprintf(&lcd_str, " Released");
        }

    }

    return (EXIT_SUCCESS);
}
