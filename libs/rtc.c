// =============================================================================
// Libraries
// =============================================================================
#include "../headers/i2c.h"
#include "../headers/rtc.h" // self
// =============================================================================

// ============================================================================
// Static Functions
// =============================================================================
static uint8_t dec_to_bcd(uint8_t val)
{
    return ((val / 10 * 16) + (val % 10));
}

static uint8_t bcd_to_dec(uint8_t val)
{
    return ((val / 16 * 10) + (val % 16));
}
// =============================================================================

// =============================================================================
// Functions
// =============================================================================
void rtc_init(void)
{
    i2c_start();
    i2c_write(RTC_ADDRESS << 1); // Write mode
    i2c_write(0x00);             // Seconds register

    // Write 00 seconds, CH=0 to start clock
    i2c_write(dec_to_bcd(0) & 0x7F);

    i2c_stop();
}

void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    i2c_start();
    i2c_write(RTC_ADDRESS << 1); // Write mode
    i2c_write(0x00);             // Seconds register

    i2c_write(dec_to_bcd(seconds) & 0x7F); // Seconds
    i2c_write(dec_to_bcd(minutes));        // Minutes
    i2c_write(dec_to_bcd(hours));          // Hours

    i2c_stop();
}

void rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds)
{
    i2c_start();
    i2c_write(RTC_ADDRESS << 1); // Write mode
    i2c_write(0x00);             // Seconds register

    i2c_start();
    i2c_write((RTC_ADDRESS << 1) | 1); // Read mode

    *seconds = bcd_to_dec(i2c_read_ack() & 0x7F); // Seconds
    *minutes = bcd_to_dec(i2c_read_ack());        // Minutes
    *hours = bcd_to_dec(i2c_read_nack());         // Hours

    i2c_stop();
}
// =============================================================================