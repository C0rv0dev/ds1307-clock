#ifndef I2C_H
#define I2C_H

#include "globals.h"

#include <avr/io.h>
#include <util/delay.h>

void i2c_delay();
void i2c_start();
void i2c_stop();
uint8_t i2c_write(uint8_t data);
void i2c_write_bit(uint8_t bit);

uint8_t i2c_read_ack();
uint8_t i2c_read_nack();

#endif // I2C_H