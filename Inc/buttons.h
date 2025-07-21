#pragma once

#include "utils.h"

typedef enum {
    BUTTON_EVENT_NONE = 0,
    BUTTON_EVENT_LONG_LEFT,
    BUTTON_EVENT_SHORT_RIGHT
} ButtonEvent;

void buttons_init();
ButtonEvent buttons_get_event();
