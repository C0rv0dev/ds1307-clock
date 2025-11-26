/**
 * ATTiny13A, DS1307 and LCD1602 with PCF8574T I2C backpack
 *
 * Pin connections:
 * ATTiny13A  |  DS1307  |  LCD1602 I2
 * -----------------------------
 *  PB0      |   SCL    |   SCL
 *  PB1      |   SDA    |   SDA
 */

// =============================================================================
// Libraries
// =============================================================================
#include "headers/globals.h"

#include <avr/io.h>
#include <util/delay.h>

#include "headers/lcd.h"
#include "headers/rtc.h"
// =============================================================================

// =============================================================================
// Main
// =============================================================================
int main()
{
    lcd_init();
    rtc_init();

    // Splash screen
    lcd_set_cursor(0, 0);
    lcd_print("    RTC Clock   ");
    _delay_ms(2000);
    lcd_clear();
    
    // set hour to computer time
    rtc_set_time(14, 21, 0); // Set initial time to 14:21:00

    // Fetch time
    for (;;)
    {
        uint8_t h, m, s;
        rtc_get_time(&h, &m, &s);

        // Display time using a single small buffer to reduce flash/code size
        char buf[9];
        buf[2] = ':';
        buf[5] = ':';
        buf[8] = '\0';
        buf[0] = '0' + (h / 10);
        buf[1] = '0' + (h % 10);
        buf[3] = '0' + (m / 10);
        buf[4] = '0' + (m % 10);
        buf[6] = '0' + (s / 10);
        buf[7] = '0' + (s % 10);

        lcd_set_cursor(0, 0);
        lcd_print("Time: ");
        lcd_print(buf);
        _delay_ms(1000);
    }
}
// =============================================================================
