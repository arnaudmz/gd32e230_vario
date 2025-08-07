#include "battery.h"
#include "buttons.h"
#include "config.h"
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
    buttons_suspend();
    lcd_suspend();
    gps_suspend();
    battery_suspend();
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    pmu_to_standbymode();
}

int main(void) {
    static uint32_t last_temp_press_ts = 0;
    static uint32_t last_battery_ts = 0;
    config_init();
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
                metric.bat_status = battery_compute();
                temp_press_start_adc_conv();
                temp_press_get_values();
                metrics_init(&last_alt, &last_temp, &last_raw_gps,
                             &last_valid_gps);
                break;
            case RUN_MODE_RUNNING:
            case RUN_MODE_SHUTING_DOWN:
                temp_press_start_adc_conv();
                if (gps_gather_next_frame()) {
                    nmea_parser_decode();
                } else {
                    delay_1ms(100);
                }
                if ((HAL_GetTick() - last_temp_press_ts) > 500) {
                    temp_press_get_values();
                    metrics_update();
                    last_temp_press_ts = HAL_GetTick();
                }
                if ((HAL_GetTick() - last_battery_ts) > 5000) {
                    metric.bat_status = battery_compute();
                    last_battery_ts = HAL_GetTick();
                }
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
