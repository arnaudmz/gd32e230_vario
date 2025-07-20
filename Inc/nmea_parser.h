// vim:et:ts=4:sw=4:si
/*
 * SPDX-FileCopyrightText: 2015-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "utils.h"

typedef enum {
    GPS_FIX_INVALID,            /*!< Not fixed */
    GPS_FIX_GPS,                /*!< GPS */
    GPS_FIX_DGPS,               /*!< Differential GPS */
} gps_fix_t;

typedef enum {
    GPS_MODE_INVALID = 1, /*!< Not fixed */
    GPS_MODE_2D,          /*!< 2D GPS */
    GPS_MODE_3D           /*!< 3D GPS */
} gps_fix_mode_t;

typedef struct {
    uint8_t hour;               /*!< Hour */
    uint8_t minute;             /*!< Minute */
    uint8_t second;             /*!< Second */
    uint16_t thousand;          /*!< Thousand */
} gps_time_t;

typedef enum {
    STATEMENT_UNKNOWN = 0,      /*!< Unknown statement */
    STATEMENT_GGA,              /*!< GGA */
    STATEMENT_RMC,              /*!< RMC */
} nmea_statement_t;

typedef struct {
    int32_t altitude;           /*!< Altitude (meters*10) */
    gps_fix_t fix;              /*!< Fix status */
    gps_fix_mode_t fix_mode;    /*!< Fix Mode status */
    gps_time_t tim;             /*!< time in UTC */
    bool valid;                 /*!< GPS validity */
    int16_t speed;              /*!< Ground speed, unit: km/h*10 */
} gps_t;

extern gps_t last_raw_gps;
extern gps_t last_valid_gps;

void nmea_parser_init(const char *uart_buffer);
void nmea_parser_decode();
uint32_t nmea_gps_to_ts_ms(gps_t *g);
