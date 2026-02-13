/* 
 * File:   uart.h
 * Author: jeffj
 *
 * Created on November 21, 2024, 1:01 PM
 */

#ifndef UART_H
#define UART_H

#include <avr/io.h>

// Function Prototypes
void uart_init(uint16_t baudrate);
void uart_transmit(char data);
void uart_transmit_string(const char *str);

#endif // UART_H
