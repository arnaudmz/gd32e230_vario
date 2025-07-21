#include "buttons.h"

void buttons_init() {
}

ButtonEvent buttons_get_event() {
    static uint32_t event_start_ts = 0;
    static uint8_t last_event = 0;
    uint8_t p0 = gpio_input_bit_get(GPIOA, GPIO_PIN_0);
    if (p0 == SET) {
        if (last_event == 0) {
            event_start_ts = HAL_GetTick();
	    last_event = 1;
        } else if ((HAL_GetTick() - event_start_ts) > 2000) {
            last_event = 0;
            return BUTTON_EVENT_LONG_LEFT;
	    }
    } else {
	    last_event = 0;
    }
    uint8_t p1 = gpio_input_bit_get(GPIOA, GPIO_PIN_1);
    if (p1 == RESET) {
        return BUTTON_EVENT_SHORT_RIGHT;
    }
    return BUTTON_EVENT_NONE;
}
