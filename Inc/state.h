#pragma once

#include "metrics.h"
#include "utils.h"

typedef enum {
    FLIGHT_STATE_INIT = 0,
    FLIGHT_STATE_GROUNDED,
    FLIGHT_STATE_FLYING,
    FLIGHT_STATE_MAYBE_LANDING,
} FlightState;

typedef struct {
    FlightState flight_state;
    uint32_t flight_start_ts;
} State;

extern State state;

void state_compute();
