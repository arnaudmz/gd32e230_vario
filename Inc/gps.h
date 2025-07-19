
#pragma once

#include <gd32e23x.h>
#include "gd32e23x_usart.h"
#include <systick.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include <string.h>

void gps_init();
void gps_suspend();
void gps_wait_for_next_frame();

extern uint8_t gps_buffer[];
extern uint32_t gps_buffer_len;
