#include "render.h"
#include "lcd.h"
#include "metrics.h"
#include "nmea_parser.h"
#include "state.h"
#include "system.h"

static uint32_t last_blink_ts = 0;
bool blink = false;
static void render_normal_display() {
    if ((HAL_GetTick() - last_blink_ts) > 500) {
        blink = !blink;
        last_blink_ts = HAL_GetTick();
    }
    lcd_set_digit(LCD_DIGIT_VARIO_TENS,
                metric.delta_alt < 0 ? LCD_CHAR_MINUS : LCD_CHAR_BLANK);
    segs[51].s = metric.delta_alt < 0 ? LCD_CHAR_DOWN_ARROW : LCD_CHAR_UP_ARROW;
    lcd_set_digit(LCD_DIGIT_VARIO_UNITS, abs(metric.delta_alt / 10));
    lcd_set_digit(LCD_DIGIT_VARIO_DECIS, abs(metric.delta_alt % 10));
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, *(metric.sensor_last_temp) / 1000);
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (*(metric.sensor_last_temp) / 100) % 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS,
                  ((metric.gps_last_raw->tim.hour + 2) % 24) / 10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS,
                  ((metric.gps_last_raw->tim.hour + 2) % 24) % 10);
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
    lcd_set_digit(LCD_DIGIT_SPEED_HUNDS, metric.gps_last_raw->speed > 1000
                                             ? metric.gps_last_raw->speed / 1000
                                             : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_TENS, metric.gps_last_raw->speed > 100
                                            ? (metric.gps_last_raw->speed % 1000) / 100
                                            : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_SPEED_UNITS,
                  (metric.gps_last_raw->speed % 100) / 10);
    lcd_set_digit(LCD_DIGIT_SPEED_DECIS, metric.gps_last_raw->speed % 10);
    uint8_t bc = 0;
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
    switch (metric.gps_last_raw->fix) {
        case GPS_FIX_INVALID:
            segs[6].s = blink ? 0x1 : 0;
            segs[7].s = blink ? 0 : 0x1;
            break;
        case GPS_FIX_GPS:
            segs[6].s = blink ? 0xe: 0x2;
            segs[7].s = 0x1;
            break;
        case GPS_FIX_DGPS:
            segs[6].s = 0xe;
            segs[7].s = 0xf;
            break;
    }
    if (state.flight_start_ts > 0) {
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS,
                    metric.flight_duration_in_minutes > 600
                        ? metric.flight_duration_in_minutes / 600
                        : LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS,
                      (metric.flight_duration_in_minutes % 600) / 60);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS,
                      (metric.flight_duration_in_minutes % 60) / 10);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS,
                      metric.flight_duration_in_minutes % 60);
    } else {
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS, LCD_CHAR_BLANK);
    }
    switch (state.flight_state) {
        case FLIGHT_STATE_GROUNDED:
            segs[5].s = 0x4;
            break;
        case FLIGHT_STATE_FLYING:
            segs[5].s = 0x8;
            break;
        case FLIGHT_STATE_MAYBE_LANDING:
            segs[5].s = 0xc;
            break;
        default:
            segs[5].s = 0x0;
            break;
    }
}

static void render_startup_display() {
    int8_t seconds = 3 - (HAL_GetTick() / 1000);
    if (seconds >= 0) {
        lcd_set_digit(LCD_DIGIT_VARIO_UNITS, seconds);
    }
}

void render_compute_display() {
    switch (state.run_mode) {
        case RUN_MODE_STARTUP:
            render_startup_display();
            break;
        case RUN_MODE_RUNNING:
            render_normal_display();
            break;
        default:
            break;
    }
}
