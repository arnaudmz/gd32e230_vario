#pragma once

#include <gd32e23x.h>
#include <systick.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include <string.h>

#define LCD_CHAR_BLANK 0xa
#define LCD_CHAR_MINUS 0xb

typedef enum {
    LCD_DIGIT_SPEED_TENS = 0,
    LCD_DIGIT_SPEED_UNITS,
    LCD_DIGIT_SPEED_DECIS,
    LCD_DIGIT_TEMPERATURE_HUNDS,
    LCD_DIGIT_TEMPERATURE_TENS,
    LCD_DIGIT_TEMPERATURE_UNITS,
    LCD_DIGIT_TIME_HOURS_TENS,
    LCD_DIGIT_TIME_HOURS_UNITS,
    LCD_DIGIT_TIME_MINUTES_TENS,
    LCD_DIGIT_TIME_MINUTES_UNITS,
} LCDDigit;

void lcd_init();
void lcd_set_digit(LCDDigit d, uint8_t value);
void lcd_display_refresh();
void lcd_suspend();
