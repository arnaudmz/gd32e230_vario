#include "render.h"
#include "config.h"
#include "lcd.h"
#include "state.h"

static uint32_t last_blink_ts = 0;
bool blink = false;

static void render_normal_display() {
    if ((HAL_GetTick() - last_blink_ts) > 500) {
        blink = !blink;
        last_blink_ts = HAL_GetTick();
    }
    lcd_set_digit(LCD_DIGIT_VARIO_TENS,
                metric.delta_alt < 0 ? LCD_CHAR_MINUS : LCD_CHAR_BLANK);
    segs[51].s =
        metric.delta_alt < 0
            ? LCD_CHAR_DOWN_ARROW
            : (metric.delta_alt == 0 ? 0 : LCD_CHAR_UP_ARROW);
    lcd_set_digit(LCD_DIGIT_VARIO_UNITS, abs(metric.delta_alt / 10));
    lcd_set_digit(LCD_DIGIT_VARIO_DECIS, abs(metric.delta_alt % 10));

    // Display temperature
    if (*(metric.sensor_last_temp) <= -1000) {
        segs[5].s = 0x2;
    }
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS,
                  abs(*(metric.sensor_last_temp)) > 1000
                      ? abs(*(metric.sensor_last_temp)) / 1000
                      : (*(metric.sensor_last_temp) <= 0) ? LCD_CHAR_MINUS: LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (abs(*(metric.sensor_last_temp)) / 100) % 10);

    // Display time
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS,
                  ((metric.gps_last_raw->tim.hour +
                    (config_get()->utc_offset_minutes / 60)) %
                   24) /
                      10);
    lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS,
                  ((metric.gps_last_raw->tim.hour +
                    (config_get()->utc_offset_minutes / 60)) %
                   24) %
                      10);
    if(blink) {
        segs[57].s &= 0x7;
    }
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS,
                  (metric.gps_last_raw->tim.minute)
                   / 10);
    lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS,
                  metric.gps_last_raw->tim.minute % 10);
    int32_t alt;
    if (metric.gps_last_raw->fix > GPS_FIX_INVALID) {
        // show separation lines
        segs[44].s = LCD_CHAR_SEPARATION_LINES;
        // show speed units
        segs[35].s = LCD_CHAR_SPEED_UNITS_HKM;
        alt = metric.gps_last_valid->altitude;
        lcd_set_digit(LCD_DIGIT_SPEED_HUNDS,
                      metric.gps_last_raw->speed >= 1000
                          ? (metric.gps_last_raw->speed % 10000) / 1000
                          : LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_TENS,
                      metric.gps_last_raw->speed >= 100
                          ? (metric.gps_last_raw->speed % 1000) / 100
                          : LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_UNITS,
                      (metric.gps_last_raw->speed % 100) / 10);
        if (metric.delta_alt < 0) {
            // display L/D ratio
            int32_t ld =
                100 * metric.gps_last_raw->speed / (36 * -metric.delta_alt);
            lcd_set_digit(LCD_DIGIT_LD_RATIO_TENS,
                          ld >= 100 ? (ld % 1000) / 100 : LCD_CHAR_BLANK);
            lcd_set_digit(LCD_DIGIT_LD_RATIO_UNITS, (ld % 100) / 10);
            lcd_set_digit(LCD_DIGIT_LD_RATIO_DECIS, ld % 10);
        } else {
            lcd_set_digit(LCD_DIGIT_LD_RATIO_TENS, LCD_CHAR_BLANK);
            lcd_set_digit(LCD_DIGIT_LD_RATIO_UNITS, LCD_CHAR_BLANK);
            lcd_set_digit(LCD_DIGIT_LD_RATIO_DECIS, LCD_CHAR_BLANK);
        }
    } else {
        alt = *metric.sensor_last_alt / 100;
        lcd_set_digit(LCD_DIGIT_SPEED_HUNDS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_TENS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_UNITS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_DECIS, LCD_CHAR_BLANK);
    }
    if (alt < 0) {
        alt = 0;
    }
    lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS,
                  alt >= 1000 ? (alt % 10000) / 1000 : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS,
                  alt >= 100 ? (alt % 1000) / 100 : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS,
                  alt >= 10 ? (alt % 100) / 10 : LCD_CHAR_BLANK);
    lcd_set_digit(LCD_DIGIT_ALTITUDE_UNITS, alt % 10);
    uint8_t bc = 0;
    bool is_charging = metric.bat_status->chrg_standby_status == 1 &&
                       metric.bat_status->chrg_status == 0;
    switch (metric.bat_status->bat_level) {
        case BAT_LEVEL_0_25:
            bc = blink ? 0x1 : 0;
            break;
        case BAT_LEVEL_25_50:
            bc = is_charging ? (blink ? 0x5 : 0x1) : 0x5;
            break;
        case BAT_LEVEL_50_75:
            bc = is_charging ? (blink ? 0x7 : 0x1) : 0x7;
            break;
        case BAT_LEVEL_75_100:
            bc = is_charging ? (blink ? 0xf : 0x1) : 0xf;
            break;
    }
    segs[52].s = bc;
    switch (metric.gps_last_raw->fix) {
        case GPS_FIX_INVALID:
            segs[6].s = blink ? 0x1 : 0;
            segs[7].s = blink ? 0x1 : 0;
            break;
        case GPS_FIX_GPS:
        case GPS_FIX_DGPS:
            segs[6].s = 0xe;
            segs[7].s = 0x1;
            if (last_raw_gps.sats_in_use > 5) {
                segs[7].s |= 0x8;
            }
            if (last_raw_gps.sats_in_use > 12) {
                segs[7].s |= 0x4;
            }
            if (last_raw_gps.sats_in_use > 18) {
                segs[7].s |= 0x2;
            }
            break;
    }
    if (state.flight_start_ts > 0) {
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS,
                      (metric.flight_duration_in_minutes > 600)
                          ? metric.flight_duration_in_minutes / 600
                          : LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS,
                      (metric.flight_duration_in_minutes % 600) / 60);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS,
                      (metric.flight_duration_in_minutes % 60) / 10);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS,
                      metric.flight_duration_in_minutes % 10);
    } else {
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS, LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS, LCD_CHAR_BLANK);
    }
    switch (state.flight_state) {
        case FLIGHT_STATE_GROUNDED:
            segs[5].s |= 0x4;
            break;
        case FLIGHT_STATE_FLYING:
            segs[5].s |= 0x8;
            break;
        case FLIGHT_STATE_MAYBE_LANDING:
            segs[5].s |= 0xc;
            break;
        default:
            segs[5].s &= ~0xc;
            break;
    }
}

static void render_startup_display() {
    int8_t step = 7 - (HAL_GetTick() / 500);
    switch (step) {
        case 6:
            segs[48].s = 0x5;
            segs[47].s = 0xf;
            break;
        case 5:
            segs[48].s = 0x5;
            segs[47].s = 0x7;
            break;
        case 4:
            segs[48].s = 0x5;
            segs[47].s = 0x3;
            break;
        case 3:
            segs[48].s = 0x5;
            segs[47].s = 0x1;
            break;
        case 2:
            segs[48].s = 0x5;
            segs[47].s = 0x0;
            break;
        case 1:
            segs[48].s = 0x4;
            segs[47].s = 0x0;
            break;
        case 0:
            segs[48].s = 0x0;
            segs[47].s = 0x0;
            break;
        default:
            break;
    }
}

static void render_shutdown_display() {
    int8_t step = 7 - ((HAL_GetTick()  - state.shutdown_start_ts) / 200);
    switch (step) {
        case 7:
            segs[48].s = 0x5;
            segs[47].s = 0xf;
            break;
        case 6:
            segs[48].s = 0x5;
            segs[47].s = 0x7;
            break;
        case 5:
            segs[48].s = 0x5;
            segs[47].s = 0x3;
            break;
        case 4:
            segs[48].s = 0x5;
            segs[47].s = 0x1;
            break;
        case 3:
            segs[48].s = 0x5;
            segs[47].s = 0x0;
            break;
        case 2:
            segs[48].s = 0x4;
            segs[47].s = 0x0;
            break;
        case 1:
            segs[48].s = 0x0;
            segs[47].s = 0x0;
            break;
        default:
            break;
    }
}

static void render_setting_tz() {
    if ((HAL_GetTick() - last_blink_ts) > 500) {
        blink = !blink;
        last_blink_ts = HAL_GetTick();
    }
    if (blink) {
      lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS, config_get()->utc_offset_minutes < 0
                                              ? LCD_CHAR_MINUS
                                              : LCD_CHAR_BLANK);
      lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS,
                    abs(config_get()->utc_offset_minutes / 60) / 10);
      lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS,
                    abs(config_get()->utc_offset_minutes / 60) % 10);
        segs[50].s = 0x8;
        segs[40].s &= ~0x1;
    } else {
      lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS, LCD_CHAR_BLANK);
      lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS, LCD_CHAR_BLANK);
      lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS, LCD_CHAR_BLANK);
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
        case RUN_MODE_SHUTING_DOWN:
            render_shutdown_display();
            break;
        case RUN_MODE_SETTING_TZ:
            render_setting_tz();
            break;
        default:
            break;
    }
}
