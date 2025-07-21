#pragma once

#include "utils.h"

typedef enum {
    BAT_LEVEL_0_25 = 0,
    BAT_LEVEL_25_50,
    BAT_LEVEL_50_75,
    BAT_LEVEL_75_100,
} BatLevel;

typedef enum {
    CHRG_STANDBY_CHARGED = 0,
    CHRG_STANDBY_NOT_CHARGED,
} ChrgStandbyStatus;

typedef enum {
    CHRG_CHARGING = 0,
    CHRG_NOT_CHARGING,
} ChrgStatus;

typedef struct {
    BatLevel bat_level;
    ChrgStatus chrg_status;
    ChrgStandbyStatus chrg_standby_status;
} BatStatus;

void battery_init();
void battery_suspend();
BatStatus *battery_compute();
