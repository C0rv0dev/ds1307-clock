// =============================================================================
// Libraries
// =============================================================================
#include "../headers/i2c.h"
#include "../headers/lcd.h" // self

// =============================================================================

// =============================================================================
// Functions
// =============================================================================
// Initialize the LCD
void lcd_init()
{
    _delay_ms(50); // Wait for LCD to power up

    // Initialize LCD in 4-bit mode
    lcd_write_nibble(0x03, 0); // Function set
    _delay_ms(5);
    lcd_write_nibble(0x03, 0); // Function set
    _delay_us(150);
    lcd_write_nibble(0x03, 0); // Function set
    lcd_write_nibble(0x02, 0); // Set to 4-bit mode

    // Function set: 4-bit, 2 lines, 5x8 dots
    lcd_write_cmd(0x28);
    // Display ON/OFF control: display on, cursor off, blink off
    lcd_write_cmd(0x0C);
    // Entry mode set: increment cursor, no shift
    lcd_write_cmd(0x06);
    // Clear display
    lcd_write_cmd(0x01);
    _delay_ms(2);
}

// =============================================================================
// Commands
// =============================================================================
void lcd_clear()
{
    lcd_write_cmd(0x01); // Clear display command
    _delay_ms(2);        // Wait for command to execute
}

void lcd_write_data(uint8_t data)
{
    lcd_write_nibble(data >> 4, 1); // Send higher nibble
    lcd_write_nibble(data & 0x0F, 1); // Send lower nibble
    _delay_ms(2); // Data write time
}

void lcd_print(const char *str)
{
    while (*str) {
        lcd_write_data(*str++);
    }
}

void lcd_set_cursor(uint8_t col, uint8_t row)
{
    static uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row > 1) row = 1; // limit rows
    lcd_write_cmd(0x80 | (col + row_offsets[row]));
}

// =============================================================================
// Low-level commands
// =============================================================================
void lcd_write_cmd(uint8_t cmd)
{
    lcd_write_nibble(cmd >> 4, 0);   // Send higher nibble
    lcd_write_nibble(cmd & 0x0F, 0); // Send lower nibble
    _delay_ms(2);                    // Command execution time
}

void lcd_write_nibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = (nibble & 0x0F) << 4; // Assuming data lines are connected to higher nibble
    if (rs)
        data |= 0x01;
    data |= 0x08; // backlight on

    i2c_start();
    i2c_write(LCD_ADDRESS << 1);
    i2c_write(data | 0x04); // Enable high
    i2c_write(data);        // Enable low
    i2c_stop();
}
// =============================================================================