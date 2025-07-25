#pragma once

#include "utils.h"

typedef enum {
    BUTTON_EVENT_NONE = 0,
    BUTTON_EVENT_TILT,
    BUTTON_EVENT_LEFT_PRESS,
    BUTTON_EVENT_LEFT_RELEASE,
    BUTTON_EVENT_RIGHT_PRESS,
    BUTTON_EVENT_RIGHT_RELEASE,
} ButtonEvent;

void buttons_suspend();
void buttons_init();
ButtonEvent buttons_get_event();
