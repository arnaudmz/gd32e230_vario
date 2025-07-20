#include "metrics.h"

int32_t alt;
int32_t delta_alt;

void metrics_init() {
    alt = last_alt;
}

void metrics_update() {
  int32_t new_alt = alt * 9 / 10 + last_alt / 10;
  delta_alt = (new_alt / 10 - alt / 10);
  alt = new_alt;
}
