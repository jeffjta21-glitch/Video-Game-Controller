/* 
 * File:   defines.h
 * Author: jeffj
 *
 * Created on November 21, 2024, 12:31 PM
 */

#ifndef DEFINES_H
#define DEFINES_H

// ADC Channels
#define ADC_CHANNEL_X 0  // Joystick VRx
#define ADC_CHANNEL_Y 1  // Joystick VRy

// UART Baud Rate
#define UART_BAUD 9600

// LCD Pin Configuration
#define LCD_RS PD7
#define LCD_E  PD5
#define LCD_D4 PB0
#define LCD_D5 PB1
#define LCD_D6 PB2
#define LCD_D7 PB3


#define LCD_CONTROL_PORT PORTD
#define LCD_CONTROL_DDR DDRD
#define LCD_DATA_PORT PORTB
#define LCD_DATA_DDR DDRB

#define F_CPU 8000000UL

#endif // DEFINES_H
