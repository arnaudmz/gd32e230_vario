#include "battery.h"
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
    // Actual shutdown drains 28-30 uA, which is somehow OK but could be improved
    // TODO: look for device/GPIO reconfig to reduce consumption
    lcd_suspend();
    gps_suspend();
    battery_suspend();
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    pmu_to_standbymode();
}

int main(void) {
    BatStatus *bs;
    system_init();
    buttons_init();
    lcd_init();
    gps_init();
    while (state.run_mode != RUN_MODE_SHUTDOWN) {
        switch (state.run_mode) {
            case RUN_MODE_STARTUP:
                delay_1ms(100);
                break;
            case RUN_MODE_NORMAL_INIT:
                nmea_parser_init((const char *) gps_buffer);
                gps_start();
                temp_press_init();
                battery_init();
                temp_press_start_adc_conv();
                temp_press_get_values();
                metrics_init(&last_alt, &last_temp, &last_raw_gps,
                             &last_valid_gps);
                break;
            case RUN_MODE_RUNNING:
                temp_press_start_adc_conv();
                gps_wait_for_next_frame();
                nmea_parser_decode();
                temp_press_get_values();
                metrics_update();
                bs = battery_compute();
                metric.bat_status = bs;
                break;
            default:
                break;
        }
        ButtonEvent e = buttons_get_event();
        state_compute(e);
        render_compute_display();
        lcd_display_refresh();
    }
    shutdown();
}
