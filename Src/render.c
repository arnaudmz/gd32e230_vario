#include "render.h"

static uint32_t last_blink_ts = 0;
bool blink = false;
void render_compute_display() {
    if ((HAL_GetTick() - last_blink_ts) > 500) {
        blink = !blink;
        last_blink_ts = HAL_GetTick();
    }
    lcd_set_digit(LCD_DIGIT_VARIO_TENS,
                metric.delta_alt < 0 ? LCD_CHAR_MINUS : LCD_CHAR_BLANK);
    //
    segs[51].s = metric.delta_alt < 0 ? LCD_CHAR_DOWN_ARROW : LCD_CHAR_UP_ARROW;
    lcd_set_digit(LCD_DIGIT_VARIO_UNITS, abs(metric.delta_alt / 10));
    lcd_set_digit(LCD_DIGIT_VARIO_DECIS, abs(metric.delta_alt % 10));
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, *(metric.sensor_last_temp) / 1000);
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (*(metric.sensor_last_temp) / 100) % 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, metric.gps_last_raw->tim.hour / 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, metric.gps_last_raw->tim.hour % 10);
    if(blink) {
        segs[57].s &= 0x7;
    }
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, metric.gps_last_raw->tim.minute / 10);
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, metric.gps_last_raw->tim.minute % 10);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS, metric.gps_last_raw->altitude > 1000
                                                ? metric.gps_last_raw->altitude / 1000
                                                : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS,
                  metric.gps_last_raw->altitude > 100
                      ? (metric.gps_last_raw->altitude % 1000) / 100
                      : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS,
                  metric.gps_last_raw->altitude > 10
                      ? (metric.gps_last_raw->altitude % 100) / 10
                      : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_UNITS, metric.gps_last_raw->altitude % 10);
    // show separation lines
    segs[44].s = LCD_CHAR_SEPARATION_LINES;
    // show speed units
    segs[35].s = LCD_CHAR_SPEED_UNITS_HKM;
    // segs[34].s = 0x4;
    lcd_set_digit(LCD_DIGIT_SPEED_HUNDS, metric.gps_last_raw->speed > 100
                                             ? metric.gps_last_raw->speed / 100
                                             : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_TENS, metric.gps_last_raw->speed > 10
                                            ? (metric.gps_last_raw->speed % 100) / 10
                                            : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_UNITS, metric.gps_last_raw->speed % 10);
    lcd_set_digit(LCD_DIGIT_SPEED_DECIS, 0);
    uint8_t bc;
    switch (metric.bat_level) {
        case BAT_LEVEL_0_25:
            bc = blink ? 0x1: 0;
            break;
        case BAT_LEVEL_25_50:
            bc = 0x5;
            break;
        case BAT_LEVEL_50_75:
            bc = 0x7;
            break;
        case BAT_LEVEL_75_100:
            bc = 0xf;
            break;
    }
    segs[52].s = bc;
}
