#ifndef LCD_H
#define LCD_H

#include <avr/io.h>
#include <util/delay.h>

#define LCD_ADDRESS 0x27
// =============================================================================
// Function prototypes
// =============================================================================
// Initialize the LCD
void lcd_init();
// Commands
void lcd_clear();
void lcd_print(const char *str);
void lcd_set_cursor(uint8_t col, uint8_t row);
// Low-level commands
void lcd_write_cmd(uint8_t cmd);
void lcd_write_nibble(uint8_t nibble, uint8_t rs);

#endif // LCD_H