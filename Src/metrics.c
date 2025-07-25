#include "metrics.h"

Metric metric;

void metrics_init(int32_t *last_alt, int32_t *last_temp, gps_t *last_raw, gps_t *last_valid) {
    metric.sensor_last_alt = last_alt;
    metric.sensor_last_temp = last_temp;
    metric.alt = *(metric.sensor_last_alt);
    metric.gps_last_raw = last_raw;
    metric.gps_last_valid = last_valid;
}

void metrics_update() {
  int32_t new_alt = metric.alt * 19 / 20 + *(metric.sensor_last_alt) / 20;
  metric.delta_alt = (new_alt / 10 - metric.alt / 10);
  metric.alt = new_alt;
}
