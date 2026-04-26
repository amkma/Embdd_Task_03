#ifndef LCD1602_H
#define LCD1602_H

#include <stdint.h>

#define LCD1602_COLUMNS (16U)

void lcd1602_init(void);
void lcd1602_write_line(uint8_t row, const char text[LCD1602_COLUMNS]);
void lcd1602_show_temperature(int16_t temperature_tenths_c);
void lcd1602_show_fan(uint8_t duty_percent);
void lcd1602_show_overheat(uint8_t duty_percent);

#endif
