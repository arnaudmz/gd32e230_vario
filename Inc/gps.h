
#pragma once

#include "utils.h"

void gps_init();
void gps_start();
void gps_suspend();
void gps_wait_for_next_frame();

extern uint8_t gps_buffer[];
extern uint32_t gps_buffer_len;
