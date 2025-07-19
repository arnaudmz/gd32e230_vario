#include <gd32e23x.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include "sysConfig.h"
#include "lcd.h"
#include "gps.h"
#include "nmea_parser.h"
#include "temp_press.h"

static void shutdown() {
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    lcd_suspend();
    gps_suspend();
    pmu_to_standbymode();
}

int main(void) {
    /* Init periph */
    coreStart();
    nmea_parser_init((const char *) gps_buffer);
    lcd_init();
    gps_init();
    temp_press_init();
    temp_press_start_adc_conv();
    temp_press_get_values();
    int32_t alt = last_alt;
    while (1) {
        temp_press_start_adc_conv();
        gps_wait_for_next_frame();
        nmea_parser_decode();
        SEGGER_RTT_printf(0, "time: %d:%d:%d, alt: %dm, speed: %d\n", last_raw_gps.tim.hour, last_raw_gps.tim.minute, last_raw_gps.tim.second, last_raw_gps.altitude, last_raw_gps.speed);
        temp_press_get_values();
        int32_t new_alt = alt * 9 / 10 + last_alt / 10;
        int32_t delta_alt = (new_alt/10 - alt/10);
        alt = new_alt;
        //lcd_full();
        lcd_set_digit(LCD_DIGIT_SPEED_TENS, delta_alt < 0 ? LCD_CHAR_MINUS: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_UNITS, abs(delta_alt/10));
        lcd_set_digit(LCD_DIGIT_SPEED_DECIS, abs(delta_alt%10));
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, last_temp/1000);
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (last_temp/100)%10);
        lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, last_raw_gps.tim.hour/10);
        lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, last_raw_gps.tim.hour%10);
        lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, last_raw_gps.tim.minute/10);
        lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, last_raw_gps.tim.minute%10);
        lcd_set_digit(LCD_DIGIT_ALTITUDE_KILOS, last_raw_gps.altitude > 1000 ? last_raw_gps.altitude/1000: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_ALTITUDE_HUNDS, last_raw_gps.altitude > 100 ? (last_raw_gps.altitude%1000)/100: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_ALTITUDE_TENS, last_raw_gps.altitude > 10 ? (last_raw_gps.altitude%100)/10: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_ALTITUDE_UNITS, last_raw_gps.altitude%10);
        lcd_display_refresh();
    }
}

//
// 1ms tick ISR
//
void SysTick_Handler(void) {
    delay_decrement();
}
