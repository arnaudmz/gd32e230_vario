#include "render.h"
#include "lcd.h"
#include "metrics.h"
#include "nmea_parser.h"

void render_compute_display() {
    lcd_set_digit(LCD_DIGIT_VARIO_TENS,
                delta_alt < 0 ? LCD_CHAR_MINUS : LCD_CHAR_BLANK);
    //
    segs[51].s = delta_alt < 0 ? LCD_CHAR_DOWN_ARROW : LCD_CHAR_UP_ARROW;
    lcd_set_digit(LCD_DIGIT_VARIO_UNITS, abs(delta_alt / 10));
    lcd_set_digit(LCD_DIGIT_VARIO_DECIS, abs(delta_alt % 10));
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, last_temp / 1000);
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (last_temp / 100) % 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, last_raw_gps.tim.hour / 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, last_raw_gps.tim.hour % 10);
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, last_raw_gps.tim.minute / 10);
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, last_raw_gps.tim.minute % 10);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS, last_raw_gps.altitude > 1000
                                                ? last_raw_gps.altitude / 1000
                                                : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS,
                  last_raw_gps.altitude > 100
                      ? (last_raw_gps.altitude % 1000) / 100
                      : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS,
                  last_raw_gps.altitude > 10
                      ? (last_raw_gps.altitude % 100) / 10
                      : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_UNITS, last_raw_gps.altitude % 10);
    // show separation lines
    segs[44].s = LCD_CHAR_SEPARATION_LINES;
    // show speed units
    segs[35].s = LCD_CHAR_SPEED_UNITS_HKM;
    // segs[34].s = 0x4;
    lcd_set_digit(LCD_DIGIT_SPEED_HUNDS, last_raw_gps.speed > 100
                                             ? last_raw_gps.speed / 100
                                             : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_TENS, last_raw_gps.speed > 10
                                            ? (last_raw_gps.speed % 100) / 10
                                            : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_UNITS, last_raw_gps.speed % 10);
    lcd_set_digit(LCD_DIGIT_SPEED_DECIS, 0);
}
