#pragma once

#include "buttons.h"
#include "lcd.h"
#include "metrics.h"
#include "utils.h"

typedef enum {
    FLIGHT_STATE_GPS_INIT = 0,
    FLIGHT_STATE_GROUNDED,
    FLIGHT_STATE_FLYING,
    FLIGHT_STATE_MAYBE_LANDING,
} FlightState;

typedef enum {
    RUN_MODE_STARTUP = 0,
    RUN_MODE_NORMAL_INIT,
    RUN_MODE_RUNNING,
    RUN_MODE_SETTING_TZ,
    RUN_MODE_SHUTING_DOWN,
    RUN_MODE_SHUTDOWN,
} RunMode;

typedef struct {
    RunMode run_mode;
    FlightState flight_state;
    uint32_t flight_start_ts;
    uint32_t shutdown_start_ts;
} State;

extern State state;

void state_compute(ButtonEvent e);
