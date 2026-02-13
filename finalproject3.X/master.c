#include <stdint.h>
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdbool.h>

#define SPI_DDR DDRB
#define SS      PINB2
#define MOSI    PINB3
#define MISO    PINB4
#define SCK     PINB5

volatile uint8_t spi_data_ready = 0;  // Flag to indicate SPI transmission completion

ISR(SPI_STC_vect) {
    spi_data_ready = 1;  // Set flag when SPI transmission is complete
}

// SPI initialization function for the Master
void SPI_init(void) {
    SPI_DDR |= (1 << SS) | (1 << MOSI) | (1 << SCK);  // Set CS, MOSI, and SCK as outputs
    PORTB |= (1 << SS);  // Set SS high
    SPCR = (1 << SPIE) | (1 << SPE) | (1 << MSTR) | (1 << SPR1);  // Enable SPI, Master, fosc/64
    sei();  // Enable global interrupts
}

// Function to send data via SPI
void SPI_send(uint8_t data) {
    spi_data_ready = 0;  // Reset flag
    SPDR = data;  // Load data into the SPI Data Register
    while (!spi_data_ready);  // Wait for the SPI interrupt to set the flag
}

int main(void) {
    SPI_init();  // Initialize SPI

    DDRB &= ~((1 << PB1) | (1 << PB6) | (1 << PB7));  // Set PB1, PB6, PB7 as inputs
    PORTB |= (1 << PB1) | (1 << PB6) | (1 << PB7);    // Enable pull-up resistors on PB1, PB6, PB7

    DDRD &= ~((1 << PD0) | (1 << PD1));  // Set PD0, PD1 as inputs
    PORTD |= (1 << PD0) | (1 << PD1);    // Enable pull-up resistors on PD0, PD1

    ADMUX = (1 << REFS0);  // Use AVcc as reference
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);  // Enable ADC, prescaler = 64

    while (1) {
        uint16_t x_value, y_value;
        bool Joystick_Button, ButtonX, ButtonY, ButtonA, ButtonB;

        // Read joystick X
        ADMUX = (ADMUX & 0xF0) | (4 & 0x0F);
        ADCSRA |= (1 << ADSC);
        while (ADCSRA & (1 << ADSC));
        x_value = ADC;

        // Read joystick Y
        ADMUX = (ADMUX & 0xF0) | (3 & 0x0F);
        ADCSRA |= (1 << ADSC);
        while (ADCSRA & (1 << ADSC));
        y_value = ADC;

        Joystick_Button = PINB & (1 << PB1);
        ButtonX = PINB & (1 << PB6);
        ButtonY = PINB & (1 << PB7);
        ButtonA = PIND & (1 << PD0);
        ButtonB = PIND & (1 << PD1);

        uint8_t button_data = (Joystick_Button << 0) | (ButtonX << 1) | (ButtonY << 2) | (ButtonA << 3) | (ButtonB << 4);

        PORTB &= ~(1 << SS);  // Start SPI communication by pulling SS low

        // Send button states
        SPI_send(0xA0);  // Start delimiter
        SPI_send(button_data);
        SPI_send(0xA1);  // End delimiter

        // Send joystick X value
        SPI_send(0xA2);
        SPI_send(x_value & 0xFF);
        SPI_send((x_value >> 8) & 0x03);
        SPI_send(0xA3);

        // Send joystick Y value
        SPI_send(0xA4);
        SPI_send(y_value & 0xFF);
        SPI_send((y_value >> 8) & 0x03);
        SPI_send(0xA5);

        PORTB |= (1 << SS);  // End SPI communication by pulling SS high
        _delay_ms(20);
    }
    return 0;
}