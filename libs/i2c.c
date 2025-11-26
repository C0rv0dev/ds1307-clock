#include "../headers/i2c.h"

void i2c_delay()
{
    _delay_us(5);
}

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

uint8_t i2c_read_ack() {
    DDRB &= ~(1 << SDA); // Set SDA as input
    uint8_t data = 0;

    for (uint8_t i = 0; i < 8; i++) {
        PORTB |= (1 << SCL); // Release SCL high
        i2c_delay();
        data = (data <<= 1) | ((PINB & (1 << SDA)) ? 1 : 0); // Read bit
        PORTB &= ~(1 << SCL); // Pull SCL low
        i2c_delay();
    }

    // Send ACK
    DDRB |= (1 << SDA); // Set SDA as output
    PORTB &= ~(1 << SDA); // Pull SDA low for ACK
    i2c_delay();
    PORTB |= (1 << SCL); // Release SCL high
    i2c_delay();
    PORTB &= ~(1 << SCL); // Pull SCL low
    return data;
}

uint8_t i2c_read_nack() {
    DDRB &= ~(1 << SDA); // Set SDA as input
    uint8_t data = 0;

    for (uint8_t i = 0; i < 8; i++) {
        PORTB |= (1 << SCL); // Release SCL high
        i2c_delay();
        data = (data <<= 1) | ((PINB & (1 << SDA)) ? 1 : 0); // Read bit
        PORTB &= ~(1 << SCL); // Pull SCL low
        i2c_delay();
    }

    // Send NACK
    DDRB |= (1 << SDA); // Set SDA as output
    PORTB |= (1 << SDA); // Release SDA high for NACK
    i2c_delay();
    PORTB |= (1 << SCL); // Release SCL high
    i2c_delay();
    PORTB &= ~(1 << SCL); // Pull SCL low
    return data;
}
