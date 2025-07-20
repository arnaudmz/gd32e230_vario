#include "gps.h"
#include "lcd.h"
#include "metrics.h"
#include "nmea_parser.h"
#include "render.h"
#include "temp_press.h"
#include "utils.h"

static void shutdown() {
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    lcd_suspend();
    gps_suspend();
    pmu_to_standbymode();
}

int main(void) {
    /* Init periph */
    system_init();
    nmea_parser_init((const char *) gps_buffer);
    lcd_init();
    gps_init();
    temp_press_init();
    temp_press_start_adc_conv();
    temp_press_get_values();
    metrics_init();
    while (1) {
        temp_press_start_adc_conv();
        gps_wait_for_next_frame();
        nmea_parser_decode();
        //SEGGER_RTT_printf(0, "time: %d:%d:%d, alt: %dm, speed: %d\n", last_raw_gps.tim.hour, last_raw_gps.tim.minute, last_raw_gps.tim.second, last_raw_gps.altitude, last_raw_gps.speed);
        temp_press_get_values();
        metrics_update();
        render_compute_display();
        lcd_display_refresh();
    }
}
