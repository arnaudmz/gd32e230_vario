#pragma once

#include "utils.h"

#define LCD_CHAR_BLANK 0xa
#define LCD_CHAR_MINUS 0xb
#define LCD_CHAR_DOWN_ARROW 0x4
#define LCD_CHAR_UP_ARROW 0x8
#define LCD_CHAR_SEPARATION_LINES 0x8
#define LCD_CHAR_SPEED_UNITS_HKM 0x7

typedef enum {
    LCD_DIGIT_VARIO_TENS = 0,
    LCD_DIGIT_VARIO_UNITS,
    LCD_DIGIT_VARIO_DECIS,
    LCD_DIGIT_TEMPERATURE_HUNDS,
    LCD_DIGIT_TEMPERATURE_TENS,
    LCD_DIGIT_TEMPERATURE_UNITS,
    LCD_DIGIT_TIME_HOURS_TENS,
    LCD_DIGIT_TIME_HOURS_UNITS,
    LCD_DIGIT_TIME_MINUTES_TENS,
    LCD_DIGIT_TIME_MINUTES_UNITS,
    LCD_DIGIT_ALTITUDE_KILOS,
    LCD_DIGIT_ALTITUDE_HUNDS,
    LCD_DIGIT_ALTITUDE_TENS,
    LCD_DIGIT_ALTITUDE_UNITS,
    LCD_DIGIT_SPEED_HUNDS,
    LCD_DIGIT_SPEED_TENS,
    LCD_DIGIT_SPEED_UNITS,
    LCD_DIGIT_SPEED_DECIS,
    LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS,
    LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS,
    LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS,
    LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS,
    LCD_DIGIT_LD_RATIO_TENS,
    LCD_DIGIT_LD_RATIO_UNITS,
    LCD_DIGIT_LD_RATIO_DECIS,
} LCDDigit;

void lcd_init();
void lcd_set_digit(LCDDigit d, uint8_t value);
void lcd_display_refresh();
void lcd_suspend();
void lcd_wipe();
void lcd_full();
void lcd_backlight_on();
void lcd_backlight_off();

typedef struct __attribute__((packed)) {
    uint8_t padding:4;
    uint8_t s:4;
} segments;

extern segments segs[];
