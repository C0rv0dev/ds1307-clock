#ifndef RTC_H
#define RTC_H

#define RTC_ADDRESS 0x68

void rtc_init(void);
void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds);
void rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds);

#endif // RTC_H
