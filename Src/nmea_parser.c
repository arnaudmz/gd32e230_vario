// vim:et:ts=4:sw=4:si
/*
 * SPDX-FileCopyrightText: 2015-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include "nmea_parser.h"

#define NMEA_MAX_STATEMENT_ITEM_LENGTH (16)

typedef struct {
    uint8_t item_pos;           /*!< Current position in item */
    uint8_t item_num;           /*!< Current item number */
    uint8_t asterisk;           /*!< Asterisk detected flag */
    uint8_t crc;                /*!< Calculated CRC value */
    uint8_t parsed_statement;   /*!< OR'd of statements that have been parsed */
    uint8_t cur_statement;      /*!< Current statement ID */
    uint32_t all_statements;    /*!< All statements mask */
    char item_str[NMEA_MAX_STATEMENT_ITEM_LENGTH];      /*!< Current item */
    gps_t *gps;                 /*!< Parent class */
    const char *buffer;         /*!< Runtime buffer */
} gps_parser_t;

gps_parser_t parser;
gps_t last_raw_gps = {
    .lat = {0.0, 0, NMEA_CARDINAL_DIR_WEST},
    .lon = {0.0, 0, NMEA_CARDINAL_DIR_NORTH},
    .altitude = 0.0,
    .geoid_sep = 0.0,
    .cog = 0.0,
    .date = { 1, 1, 2000},
    .dop_h = 0.0,
    .sats_in_use = 0,
    .tim = {0, 0, 0, 0},
    .valid = false,
    .speed = 0,
    .variation = 0.0,
};

gps_t last_valid_gps = {
    .lat = {0.0, 0, NMEA_CARDINAL_DIR_WEST},
    .lon = {0.0, 0, NMEA_CARDINAL_DIR_NORTH},
    .altitude = 0.0,
    .geoid_sep = 0.0,
    .cog = 0.0,
    .date = { 1, 1, 2000},
    .dop_h = 0.0,
    .sats_in_use = 0,
    .tim = {0, 0, 0, 0},
    .valid = false,
    .speed = 0,
    .variation = 0.0,
};

uint32_t crc_errors = 0;
uint32_t parse_errors = 0;
uint32_t parse_successes = 0;
uint32_t parses_complete = 0;
uint32_t unknown_statement_errors = 0;

//static void parse_lat_long(gps_parser_t *gps_parser, nmea_position_t *pos) {
//    float ll = strtof(gps_parser->item_str, NULL);
//    int deg = ((int) ll) / 100;
//    double min = ll - (deg * 100);
//
//    pos->degrees = deg;
//    pos->minutes = min;
//}

static inline uint8_t convert_two_digit2number(const char *digit_char) {
    return 10 * (digit_char[0] - '0') + (digit_char[1] - '0');
}

static void parse_utc_time(gps_parser_t *gps_parser) {
    if(gps_parser->item_str[0] > '9' || gps_parser->item_str[0] < '0') {
        gps_parser->gps->tim.hour = 88;
        gps_parser->gps->tim.minute = 88;
        gps_parser->gps->tim.second = 88;
        gps_parser->gps->tim.thousand = 888;

    } else {
        gps_parser->gps->tim.hour =
            convert_two_digit2number(gps_parser->item_str + 0);
        gps_parser->gps->tim.minute =
            convert_two_digit2number(gps_parser->item_str + 2);
        gps_parser->gps->tim.second =
            convert_two_digit2number(gps_parser->item_str + 4);
        if (gps_parser->item_str[6] == '.') {
            uint16_t tmp = 0;
            uint8_t i = 7;

            while (gps_parser->item_str[i]) {
                tmp = 10 * tmp + gps_parser->item_str[i] - '0';
                i++;
            }
            gps_parser->gps->tim.thousand = tmp;
        }
    }
}

static void parse_gga(gps_parser_t *gps_parser) {
    /* Process GGA statement */
    switch (gps_parser->item_num) {
        case 1:                /* Process UTC time */
            //parse_utc_time(gps_parser);
            break;
        case 2:                /* Latitude */
            //parse_lat_long(gps_parser, &(gps_parser->gps->lat));
            break;
        case 3:                /* Latitude north(1)/south(-1) information */
            //switch (gps_parser->item_str[0]) {
            //    case NMEA_CARDINAL_DIR_NORTH:
            //    case NMEA_CARDINAL_DIR_SOUTH:
            //        gps_parser->gps->lat.cardinal = (nmea_cardinal_t) gps_parser->item_str[0];
            //        break;
            //    default:
            //        gps_parser->gps->lat.cardinal = NMEA_CARDINAL_DIR_UNKNOWN;
            //}
            break;
        case 4:                /* Longitude */
           // parse_lat_long(gps_parser, &(gps_parser->gps->lon));
            break;
        case 5:                /* Longitude east(1)/west(-1) information */
            //switch (gps_parser->item_str[0]) {
            //    case NMEA_CARDINAL_DIR_EAST:
            //    case NMEA_CARDINAL_DIR_WEST:
            //        gps_parser->gps->lon.cardinal = (nmea_cardinal_t) gps_parser->item_str[0];
            //        break;
            //    default:
            //        gps_parser->gps->lon.cardinal = NMEA_CARDINAL_DIR_UNKNOWN;
            //}
            break;
        case 6:                /* Fix status */
            gps_parser->gps->fix = (gps_fix_t) strtol(gps_parser->item_str, NULL, 10);
            break;
        case 7:                /* Satellites in use */
            //gps_parser->gps->sats_in_use = (uint8_t) strtol(gps_parser->item_str, NULL, 10);
            break;
        case 8:                /* HDOP */
            //gps_parser->gps->dop_h = strtof(gps_parser->item_str, NULL);
            break;
        case 9:                /* Altitude */
            //gps_parser->gps->altitude = strtof(gps_parser->item_str, NULL);
            gps_parser->gps->altitude = strtol(gps_parser->item_str, NULL, 10);
            break;
        case 11:               /* Altitude above ellipsoid */
            //gps_parser->gps->geoid_sep = strtof(gps_parser->item_str, NULL);
            break;
        default:
            break;
    }
}

static void parse_rmc(gps_parser_t *gps_parser) {
    /* Process GPRMC statement */
    switch (gps_parser->item_num) {
        case 1:                /* Process UTC time */
            parse_utc_time(gps_parser);
            break;
        case 2:                /* Process valid status */
            gps_parser->gps->valid = (gps_parser->item_str[0] == 'A');
            break;
        case 3:                /* Latitude */
            //parse_lat_long(gps_parser, &(gps_parser->gps->lat));
            break;
        case 4:                /* Latitude north(1)/south(-1) information */
            //switch (gps_parser->item_str[0]) {
            //    case NMEA_CARDINAL_DIR_NORTH:
            //    case NMEA_CARDINAL_DIR_SOUTH:
            //        gps_parser->gps->lat.cardinal = (nmea_cardinal_t) gps_parser->item_str[0];
            //        break;
            //    default:
            //        gps_parser->gps->lat.cardinal = NMEA_CARDINAL_DIR_UNKNOWN;
            //}
            break;
        case 5:                /* Longitude */
            //parse_lat_long(gps_parser, &(gps_parser->gps->lon));
            break;
        case 6:                /* Longitude east(1)/west(-1) information */
            //switch (gps_parser->item_str[0]) {
            //    case NMEA_CARDINAL_DIR_EAST:
            //    case NMEA_CARDINAL_DIR_WEST:
            //        gps_parser->gps->lon.cardinal = (nmea_cardinal_t) gps_parser->item_str[0];
            //        break;
            //    default:
            //        gps_parser->gps->lon.cardinal = NMEA_CARDINAL_DIR_UNKNOWN;
            //}
            break;
        case 7:                /* Process ground speed in unit km/h */
            //gps_parser->gps->speed = strtof(gps_parser->item_str, NULL) * 1.852;
            gps_parser->gps->speed = strtol(gps_parser->item_str, NULL, 10) * 1.852;
            break;
        case 8:                /* Process true course over ground */
            //gps_parser->gps->cog = strtof(gps_parser->item_str, NULL);
            break;
        case 9:                /* Process date */
            //gps_parser->gps->date.day = convert_two_digit2number(gps_parser->item_str + 0);
            //gps_parser->gps->date.month = convert_two_digit2number(gps_parser->item_str + 2);
            //gps_parser->gps->date.year = convert_two_digit2number(gps_parser->item_str + 4);
            break;
        case 10:               /* Process magnetic variation */
            //gps_parser->gps->variation = strtof(gps_parser->item_str, NULL);
            break;
        default:
            break;
    }
}

static int parse_item(gps_parser_t *gps_parser) {
    /* start of a statement */
    if (gps_parser->item_num == 0 && gps_parser->item_str[0] == '$') {
        //if (strstr(gps_parser->item_str, "GGA")) {
        if (gps_parser->item_str[3] == 'G' && gps_parser->item_str[4] == 'G' && gps_parser->item_str[5] == 'A') {
            gps_parser->cur_statement = STATEMENT_GGA;
        //} else if (strstr(gps_parser->item_str, "RMC")) {
        } else if (gps_parser->item_str[3] == 'R' && gps_parser->item_str[4] == 'M' && gps_parser->item_str[5] == 'C') {
            gps_parser->cur_statement = STATEMENT_RMC;
        } else {
            gps_parser->cur_statement = STATEMENT_UNKNOWN;
        }
        return 0;
    }
    /* Parse each item, depend on the type of the statement */
    if (gps_parser->cur_statement == STATEMENT_GGA) {
        parse_gga(gps_parser);
    } else if (gps_parser->cur_statement == STATEMENT_RMC) {
        parse_rmc(gps_parser);
    } else {
        parse_errors++;
        return 1;
    }
    return 0;
}

void nmea_parser_decode() {
    gps_parser_t *gps_parser = &parser;
    const char *d = gps_parser->buffer;

    while (*d) {
        /* Start of a statement */
        if (*d == '$') {
            /* Reset runtime information */
            gps_parser->asterisk = 0;
            gps_parser->item_num = 0;
            gps_parser->item_pos = 0;
            gps_parser->cur_statement = 0;
            gps_parser->crc = 0;
            /* Add character to item */
            gps_parser->item_str[gps_parser->item_pos++] = *d;
            gps_parser->item_str[gps_parser->item_pos] = '\0';
        } else if (*d == ',') {
            /* Detect item separator character */
            /* Parse current item */
            parse_item(gps_parser);
            /* Add character to CRC computation */
            gps_parser->crc ^= (uint8_t) (*d);
            /* Start with next item */
            gps_parser->item_pos = 0;
            gps_parser->item_str[0] = '\0';
            gps_parser->item_num++;
        } else if (*d == '*') {
            /* End of CRC computation */
            /* Parse current item */
            parse_item(gps_parser);
            /* Asterisk detected */
            gps_parser->asterisk = 1;
            /* Start with next item */
            gps_parser->item_pos = 0;
            gps_parser->item_str[0] = '\0';
            gps_parser->item_num++;
        } else if (*d == '\r') {
            /* End of statement */
            /* Convert received CRC from string (hex) to number */
            uint8_t crc = (uint8_t) strtol(gps_parser->item_str, NULL, 16);

            /* CRC passed */
            if (gps_parser->crc == crc) {
                switch (gps_parser->cur_statement) {
                    case STATEMENT_GGA:
                        gps_parser->parsed_statement |= 1 << STATEMENT_GGA;
                        parse_successes++;
                        break;
                    case STATEMENT_RMC:
                        gps_parser->parsed_statement |= 1 << STATEMENT_RMC;
                        parse_successes++;
                        break;
                    default:
                        break;
                }
                /* Check if all statements have been parsed */
                if (((gps_parser->parsed_statement) & gps_parser->all_statements) ==
                    gps_parser->all_statements) {
                    gps_parser->parsed_statement = 0;
                    parses_complete++;
                }
            } else {
                crc_errors++;
            }
            if (gps_parser->cur_statement == STATEMENT_UNKNOWN) {
                unknown_statement_errors++;
            }
        } else {
            /* Other non-space character */
            if (!(gps_parser->asterisk)) {
                /* Add to CRC */
                gps_parser->crc ^= (uint8_t) (*d);
            }
            /* Add character to item */
            if (gps_parser->item_pos < NMEA_MAX_STATEMENT_ITEM_LENGTH - 1) {
                gps_parser->item_str[gps_parser->item_pos++] = *d;
                gps_parser->item_str[gps_parser->item_pos] = '\0';
            }
        }
        /* Process next character */
        d++;
    }
}

void nmea_parser_init(const char *uart_buffer) {
    gps_parser_t *gps_parser = &parser;

    gps_parser->gps = &last_raw_gps;
    gps_parser->buffer = uart_buffer;
    gps_parser->all_statements |= (1 << STATEMENT_GGA);
    gps_parser->all_statements |= (1 << STATEMENT_RMC);
    gps_parser->all_statements &= 0xFE;
}

bool nmea_parser_is_record_valid(char lat_cardinal, char lon_cardinal) {
    return ((nmea_cardinal_t) lat_cardinal == NMEA_CARDINAL_DIR_NORTH
            || (nmea_cardinal_t) lat_cardinal == NMEA_CARDINAL_DIR_SOUTH)
        && ((nmea_cardinal_t) lon_cardinal == NMEA_CARDINAL_DIR_WEST
            || (nmea_cardinal_t) lon_cardinal == NMEA_CARDINAL_DIR_EAST);
}
