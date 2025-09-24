#pragma once

#include "battery.h"
#include "nmea_parser.h"
#include "utils.h"

typedef struct {
    BatStatus *bat_status;
    int32_t *sensor_last_alt;
    int32_t *sensor_last_temp;
    gps_t *gps_last_raw;
    gps_t *gps_last_valid;
    int32_t alt;
    int32_t delta_alt;
    int32_t last_delta_alt;
    uint32_t flight_duration_in_minutes;
} Metric;

extern Metric metric;

void metrics_init(int32_t *last_alt, int32_t *last_temp, gps_t *last_raw, gps_t *last_valid);
void metrics_update();
