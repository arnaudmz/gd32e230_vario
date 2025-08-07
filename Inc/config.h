#pragma once
#include "utils.h"

typedef struct {
    uint8_t version;
    int16_t utc_offset_minutes;
} Config;

void config_init();
void config_save();
Config *config_get();
