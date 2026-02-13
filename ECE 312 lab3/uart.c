#include "uart.h"
#define F_CPU 8000000UL
void uart_init(uint16_t baudrate) {
    uint16_t ubrr = F_CPU / 16 / baudrate - 1; // Calculate UBRR value
    UBRR0H = (ubrr >> 8);                      // Set high byte
    UBRR0L = ubrr;                             // Set low byte
    UCSR0B = (1 << TXEN0);                     // Enable transmitter
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    // 8 data bits, no parity, 1 stop bit
}

void uart_transmit(char data) {
    while (!(UCSR0A & (1 << UDRE0)));          // Wait for the transmit buffer to be empty
    UDR0 = data;                               // Send data
}

void uart_transmit_string(const char *str) {
    while (*str) {
        uart_transmit(*str++);
    }
}

