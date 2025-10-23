#ifndef LCD_H
#define LCD_H

#include <avr/io.h>
#include <util/delay.h>

#define LCD_ADDRESS 0x27

void lcd_init();
void lcd_write_cmd(uint8_t cmd);
void lcd_write_data(uint8_t data);
void lcd_write_nibble(uint8_t nibble, uint8_t rs);

#endif // LCD_H