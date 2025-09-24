#include "metrics.h"

Metric metric;

#define ALT_HIST_SIZE 20
static int32_t alt_hist[ALT_HIST_SIZE];

void metrics_init(int32_t *last_alt, int32_t *last_temp, gps_t *last_raw, gps_t *last_valid) {
    metric.sensor_last_alt = last_alt;
    metric.sensor_last_temp = last_temp;
    metric.alt = *(metric.sensor_last_alt);
    metric.gps_last_raw = last_raw;
    metric.gps_last_valid = last_valid;
    for (uint8_t i = 0; i < ARRAY_SIZE(alt_hist); i++) {
      alt_hist[i] = *(metric.sensor_last_alt);
    }
}

void metrics_update() {
  static uint32_t last_alt_delta_ts = 0;
  uint32_t now = HAL_GetTick();
  if (last_alt_delta_ts == 0) {
    last_alt_delta_ts = now - 10000;
  }
  int32_t new_alt = metric.alt * 19 / 20 + *(metric.sensor_last_alt) / 20;
  metric.alt = new_alt;
  // shift all alts
  for (uint8_t i = 0; i < ARRAY_SIZE(alt_hist) - 1; i++) {
      alt_hist[i] = alt_hist[i + 1];
  }
  alt_hist[ARRAY_SIZE(alt_hist) - 1] = metric.alt;
  metric.delta_alt = (metric.alt - alt_hist[0]) / 100;
  metric.last_delta_alt = *(metric.sensor_last_alt) - alt_hist[0];
  //SEGGER_RTT_printf(0, "0 = %d, l=%d, d=%d\n", alt_hist[0], metric.alt, metric.delta_alt);
  last_alt_delta_ts = now;
}
