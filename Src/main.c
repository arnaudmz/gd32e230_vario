#include "adc.h"
#include "buttons.h"
#include "gps.h"
#include "lcd.h"
#include "metrics.h"
#include "nmea_parser.h"
#include "render.h"
#include "state.h"
#include "system.h"
#include "temp_press.h"

static void shutdown() {
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    lcd_suspend();
    gps_suspend();
    adc_suspend();
    pmu_to_standbymode();
}

int main(void) {
    /* Init periph */
    system_init();
    buttons_init();
    nmea_parser_init((const char *) gps_buffer);
    lcd_init();
    gps_init();
    temp_press_init();
    adc_init();
    temp_press_start_adc_conv();
    temp_press_get_values();
    metrics_init(&last_alt, &last_temp, &last_raw_gps, &last_valid_gps);
    while (1) {
        temp_press_start_adc_conv();
        gps_wait_for_next_frame();
        nmea_parser_decode();
        ////SEGGER_RTT_printf(0, "time: %d:%d:%d, alt: %dm, speed: %d\n", last_raw_gps.tim.hour, last_raw_gps.tim.minute, last_raw_gps.tim.second, last_raw_gps.altitude, last_raw_gps.speed);
        temp_press_get_values();
        metrics_update();
        metric.bat_level = adc_compute();
        //SEGGER_RTT_printf(0, "bat: %d\n", metric.bat_level);
        ButtonEvent e = buttons_get_event();
        if (e == BUTTON_EVENT_LONG_LEFT) {
            shutdown();
        }
        state_compute();
        render_compute_display();
        lcd_display_refresh();
    }
}
