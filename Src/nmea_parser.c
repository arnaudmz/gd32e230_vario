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
    .altitude = 0.0,
    .sats_in_use = 0,
    .speed = 0,
    .tim = {0, 0, 0, 0},
    .valid = false,
};

gps_t last_valid_gps = {
    .altitude = 0.0,
    .sats_in_use = 0,
    .speed = 0,
    .tim = {0, 0, 0, 0},
    .valid = false,
};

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

static int32_t parsef(const char *st, int ndigit) {
    const char *ptr = st;
    int32_t r = 0;
    bool intpart = true;
    int fpart = 0;
    int sign = 1;
    bool cont = true;
    while (cont) {
        switch (*ptr) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                r = r * 10 + (*ptr - '0');
                if (!intpart) {
                    fpart ++;
                    if (fpart == ndigit) {
                        cont = false;
                    }
                }
                ptr++;
                break;
            case '-':
                sign= -1;
                ptr++;
                break;
            case '.':
                intpart = false;
                fpart = 0;
                ptr++;
                break;
            default:
                cont = false;
                break;
        }
    }
    while (fpart < ndigit) {
        r *= 10;
        fpart ++;
    }
    r *= sign;
    return r;
}

static void parse_gga(gps_parser_t *gps_parser) {
    /* Process GGA statement */
    switch (gps_parser->item_num) {
        case 6:                /* Fix status */
            gps_parser->gps->fix = (gps_fix_t) strtol(gps_parser->item_str, NULL, 10);
            break;
        case 7:                /* Satellites in use */
            gps_parser->gps->sats_in_use = strtol(gps_parser->item_str, NULL, 10);
            break;
        case 9:                /* Altitude */
            //gps_parser->gps->altitude = atof(gps_parser->item_str);
            gps_parser->gps->altitude = strtol(gps_parser->item_str, NULL, 10);
            break;
        default:
            // All other fields are simply ignored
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
        case 7:                /* Process ground speed in unit km/h */
            //gps_parser->gps->speed = strtof(gps_parser->item_str, NULL) * 1.852;
            gps_parser->gps->speed = parsef(gps_parser->item_str, 1) * 1.852;
            break;
        default:
            // All other fields are simply ignored
            break;
    }
}

static int parse_item(gps_parser_t *gps_parser) {
    /* start of a statement */
    if (gps_parser->item_num == 0 && gps_parser->item_str[0] == '$') {
        //if (strstr(gps_parser->item_str, "GGA")) {
        if (gps_parser->item_str[3] == 'G' && gps_parser->item_str[4] == 'G' &&
            gps_parser->item_str[5] == 'A') {
          gps_parser->cur_statement = STATEMENT_GGA;
          //} else if (strstr(gps_parser->item_str, "RMC")) {
        } else if (gps_parser->item_str[3] == 'R' &&
                   gps_parser->item_str[4] == 'M' &&
                   gps_parser->item_str[5] == 'C') {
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
                        break;
                    case STATEMENT_RMC:
                        gps_parser->parsed_statement |= 1 << STATEMENT_RMC;
                        break;
                    default:
                        break;
                }
                /* Check if all statements have been parsed */
                if (((gps_parser->parsed_statement) & gps_parser->all_statements) ==
                    gps_parser->all_statements) {
                    gps_parser->parsed_statement = 0;
                }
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
    if (last_raw_gps.fix > GPS_FIX_INVALID) {
        memcpy(&last_valid_gps, &last_raw_gps, sizeof(gps_t));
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

uint32_t nmea_gps_to_ts_ms(gps_t * g) {
    static uint32_t last_valid_gps_ts = 0;
    static uint32_t last_valid_sys_ts = 0;
    uint32_t now = HAL_GetTick();
    if (!g->valid || g->fix == GPS_FIX_INVALID) {
        return last_valid_gps_ts + (now - last_valid_sys_ts);
    }
    last_valid_gps_ts = ((g->tim.hour * 60 + g->tim.minute) * 60 + g->tim.second) * 1000 + g->tim.thousand;
    last_valid_sys_ts = now;
    return last_valid_gps_ts;
}
