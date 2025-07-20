#pragma once

#include "utils.h"

typedef enum {
    BAT_LEVEL_0_25 = 0,
    BAT_LEVEL_25_50,
    BAT_LEVEL_50_75,
    BAT_LEVEL_75_100
} BatLevel;

void adc_init();
void adc_suspend();
BatLevel adc_compute();
