#ifndef I2C_H
#define I2C_H

#include <avr/io.h>
#include <util/delay.h>

#include "../globals.c"

void i2c_delay() { _delay_us(5); }

void i2c_start();
void i2c_stop();
void i2c_write_bit(uint8_t bit);
uint8_t i2c_write(uint8_t data);

#endif // I2C_H