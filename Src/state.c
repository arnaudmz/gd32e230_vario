#include "state.h"

State state = {
    .flight_state = FLIGHT_STATE_INIT,
};

void state_compute() {
    switch (state.flight_state) {
        case FLIGHT_STATE_INIT:
            break;
        case FLIGHT_STATE_GROUNDED:
            if(metric.gps_last_valid->speed > 10) {
                state.flight_state = FLIGHT_STATE_FLYING;
            }
            break;
        default:
            break;
    }
}
