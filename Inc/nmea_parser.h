// vim:et:ts=4:sw=4:si
/*
 * SPDX-FileCopyrightText: 2015-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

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

typedef struct {
    uint8_t day;                /*!< Day (start from 1) */
    uint8_t month;              /*!< Month (start from 1) */
    uint16_t year;              /*!< Year (start from 2000) */
} gps_date_t;

typedef char nmea_cardinal_t;

#define NMEA_CARDINAL_DIR_NORTH		(nmea_cardinal_t) 'N'
#define NMEA_CARDINAL_DIR_EAST		(nmea_cardinal_t) 'E'
#define NMEA_CARDINAL_DIR_SOUTH		(nmea_cardinal_t) 'S'
#define NMEA_CARDINAL_DIR_WEST		(nmea_cardinal_t) 'W'
#define NMEA_CARDINAL_DIR_UNKNOWN	(nmea_cardinal_t) '\0'

typedef struct {
    double minutes;
    int degrees;
    nmea_cardinal_t cardinal;
} nmea_position_t;

typedef enum {
    STATEMENT_UNKNOWN = 0,      /*!< Unknown statement */
    STATEMENT_GGA,              /*!< GGA */
    STATEMENT_RMC,              /*!< RMC */
} nmea_statement_t;

typedef struct {
    nmea_position_t lat;        /*!< Latitude (degrees) */
    nmea_position_t lon;        /*!< Longitude (degrees) */
    int16_t altitude;             /*!< Altitude (meters) */
    float geoid_sep;            /*!< Geoid separation (meters) */
    gps_fix_t fix;              /*!< Fix status */
    gps_fix_mode_t fix_mode;              /*!< Fix Mode status */
    uint8_t sats_in_use;        /*!< Number of satellites in use */
    gps_time_t tim;             /*!< time in UTC */
    float dop_h;                /*!< Horizontal dilution of precision */
    float dop_p;                /*!< Position dilution of precision */
    float dop_v;                /*!< Vertical dilution of precision */
    gps_date_t date;            /*!< Fix date */
    bool valid;                 /*!< GPS validity */
    int16_t speed;                /*!< Ground speed, unit: km/h */
    float cog;                  /*!< Course over ground */
    float variation;            /*!< Magnetic variation */
} gps_t;

extern gps_t last_raw_gps;
extern gps_t last_valid_gps;
extern uint32_t crc_errors;
extern uint32_t parse_errors;
extern uint32_t parse_successes;
extern uint32_t parses_complete;
extern uint32_t unknown_statement_errors;

void nmea_parser_init(const char *uart_buffer);
void nmea_parser_decode();
bool nmea_parser_is_record_valid(char lat_cardinal, char lon_cardinal);
