#include "../headers/i2c.h"

void i2c_start()
{
    // Set SDA and SCL as output
    DDRB |= (1 << SDA) | (1 << SCL);
    // Both lines high
    PORTB |= (1 << SDA) | (1 << SCL);
    i2c_delay();
    // Pull SDA low
    PORTB &= ~(1 << SDA);
    i2c_delay();
    // Pull SCL low
    PORTB &= ~(1 << SCL);
    i2c_delay();
}

void i2c_stop()
{
    PORTB &= ~(1 << SDA); // Pull SDA low
    i2c_delay();
    PORTB |= (1 << SCL); // Release SCL high
    i2c_delay();
    PORTB |= (1 << SDA); // Release SDA high
    i2c_delay();
}

void i2c_write_bit(uint8_t bit)
{
    if (bit) PORTB |= (1 << SDA); // Set SDA high
    else PORTB &= ~(1 << SDA); // Set SDA low
    i2c_delay();

    PORTB |= (1 << SCL); // Release SCL high
    i2c_delay();
    PORTB &= ~(1 << SCL); // Pull SCL low
}

uint8_t i2c_write(uint8_t data)
{
    for (uint8_t i = 0; i < 8; i++) {
        i2c_write_bit((data & 0x80) != 0); // Send MSB first
        data <<= 1; // Shift to next bit
    }

    // Release SDA for ACK bit
    DDRB &= ~(1 << SDA); // Set SDA as input
    PORTB |= (1 << SCL); // Release SCL high
    i2c_delay();

    PORTB |= (1 << SCL); // Ensure SCL is high
    uint8_t ack = (PINB & (1 << SDA)); // Read ACK bit
    PORTB &= ~(1 << SCL); // Pull SCL low
    DDRB |= (1 << SDA); // Set SDA back to output
    return ack == 0; // Return 1 if ACK received, else 0
}