#include "state.h"
#include "buttons.h"
#include "config.h"
#include "gd32e23x_gpio.h"
#include "lcd.h"

State state = {
    .run_mode = RUN_MODE_STARTUP,
    .flight_state = FLIGHT_STATE_GPS_INIT,
    .flight_start_ts = 0,
};

static void state_start_flying() {
    state.flight_state = FLIGHT_STATE_FLYING;
    state.flight_start_ts = nmea_gps_to_ts_ms(metric.gps_last_valid);
}

static void state_compute_flight_duration() {
    uint32_t flight_current_ts = nmea_gps_to_ts_ms(metric.gps_last_valid);
    metric.flight_duration_in_minutes = (flight_current_ts - state.flight_start_ts) / 60000;
}

void state_compute(ButtonEvent e) {
    static uint32_t slow_first_ts = 0;
    uint32_t now = HAL_GetTick();
    if (e == BUTTON_EVENT_TILT) {
        lcd_backlight_on();
    }
    switch (state.run_mode) {
        case RUN_MODE_STARTUP:
            if ((now / 1000) > 3) {
                state.run_mode = RUN_MODE_SHUTDOWN;
                return;
            }
            if (e == BUTTON_EVENT_RIGHT_PRESS) {
                state.run_mode = RUN_MODE_NORMAL_INIT;
            }
            break;
        case RUN_MODE_NORMAL_INIT:
            state.run_mode = RUN_MODE_RUNNING;
            break;
        case RUN_MODE_RUNNING:
            switch (e) {
                case BUTTON_EVENT_LEFT_PRESS:
                    state.shutdown_start_ts = now ;
                    state.run_mode = RUN_MODE_SHUTING_DOWN;
                    lcd_wipe();
                    break;
                case BUTTON_EVENT_RIGHT_PRESS:
                    state.run_mode = RUN_MODE_SETTING_TZ;
                    lcd_wipe();
                    break;
                default:
                    break;
            }
            switch (state.flight_state) {
                case FLIGHT_STATE_GPS_INIT:
                    if (metric.gps_last_raw->fix != GPS_FIX_INVALID) {
                        state.flight_state = FLIGHT_STATE_GROUNDED;
                    }
                    break;
                case FLIGHT_STATE_GROUNDED:
                    if (metric.gps_last_valid->speed >= 100) {
                        state_start_flying();
                    }
                    break;
                case FLIGHT_STATE_FLYING:
                    state_compute_flight_duration();
                    if (metric.gps_last_valid->speed < 20) {
                        state.flight_state = FLIGHT_STATE_MAYBE_LANDING;
                        slow_first_ts = HAL_GetTick();
                    }
                    break;
                case FLIGHT_STATE_MAYBE_LANDING:
                    state_compute_flight_duration();
                    if (metric.gps_last_valid->speed < 50) {
                        if ((HAL_GetTick() - slow_first_ts) > 30000) {
                            state.flight_state = FLIGHT_STATE_GROUNDED;
                        }
                    } else {
                        state.flight_state = FLIGHT_STATE_FLYING;
                    }
                default:
                    break;
            }
            break;
        case RUN_MODE_SETTING_TZ:
            switch (e) {
                case BUTTON_EVENT_LEFT_PRESS:
                    config_get()->utc_offset_minutes += 60;
                    if (config_get()->utc_offset_minutes > 720) {
                        config_get()->utc_offset_minutes = -720;
                    }
                    break;
                case BUTTON_EVENT_RIGHT_PRESS:
                    config_save();
                    state.run_mode = RUN_MODE_RUNNING;
                    lcd_wipe();
                    break;
                default:
                    break;
            }
            break;
        case RUN_MODE_SHUTING_DOWN:
          if (((HAL_GetTick() - state.shutdown_start_ts) > 1500) &&
              (gpio_input_bit_get(GPIOA, GPIO_PIN_0) == RESET)) {
                state.run_mode = RUN_MODE_SHUTDOWN;
          } else if (gpio_input_bit_get(GPIOA, GPIO_PIN_0) == RESET) {
                state.run_mode = RUN_MODE_RUNNING;
          }
            break;
        default:
            break;
    }
}
