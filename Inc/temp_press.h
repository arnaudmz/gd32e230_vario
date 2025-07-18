#pragma once

#include <gd32e23x.h>
#include <systick.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include <string.h>

void temp_press_init();
void temp_press_go();
extern uint32_t last_temp;
extern uint32_t last_alt;
