#include "state.h"
#include "SEGGER_RTT.h"
#include "metrics.h"
#include "nmea_parser.h"
#include "system.h"

State state = {
    .flight_state = FLIGHT_STATE_INIT,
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

void state_compute() {
    static uint32_t slow_first_ts = 0;
    switch (state.flight_state) {
        case FLIGHT_STATE_INIT:
            if (metric.gps_last_raw->fix == GPS_FIX_DGPS) {
                state.flight_state = FLIGHT_STATE_GROUNDED;
            }
            break;
        case FLIGHT_STATE_GROUNDED:
            if (metric.gps_last_valid->speed > 10) {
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
}
