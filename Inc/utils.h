#pragma once

#include <gd32e23x.h>
#include <math.h>
#include <SEGGER_RTT.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "system.h"

#define ARRAY_SIZE(arr_name)      (uint32_t)(sizeof(arr_name) / sizeof(*(arr_name)))
