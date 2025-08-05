#include "lcd.h"

// Ugly bitbanging to mimic SPI comm on the right wires
static void spi_out_single_val(uint16_t val){
    // enable NSS
    gpio_bit_reset(GPIOA, GPIO_PIN_15);
    // 9  bits are handled here
    for(uint8_t i = 0; i < 9; i++) {
        if(val & (1 << (8 - i))) {
            gpio_bit_set(GPIOA, GPIO_PIN_7);
        } else {
            gpio_bit_reset(GPIOA, GPIO_PIN_7);
        }
        gpio_bit_set(GPIOB, GPIO_PIN_1);
        gpio_bit_reset(GPIOB, GPIO_PIN_1);
    }
    // disable NSS
    gpio_bit_set(GPIOA, GPIO_PIN_15);
}

static void spi_out_vals(uint16_t *vals, uint8_t len) {
    for (uint8_t i = 0; i < len; i++) {
        spi_out_single_val(vals[i]);
    }
}

static inline void lcd_init_frame() {
    uint16_t seq[] = {0x2f, 0xb0, 0x10, 0x00, 0x81, 0xf1, 0x57, 0x60,
                    0x70, 0xa4, 0xf0, 0xa0, 0xc0, 0xa4, 0xaf};
    spi_out_vals(seq, ARRAY_SIZE(seq));
}

segments segs[60];
uint32_t last_backlight_ts;

typedef enum {
    LCD_DIGIT_DISPLAY_MODE_NORMAL = 0,
    LCD_DIGIT_DISPLAY_MODE_INVERTED = 1,
    LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET = 2,
} LCDDigitDisplayMode;

typedef struct {
    segments *lo;
    segments *hi;
    LCDDigitDisplayMode mode;
    uint8_t extra_low_val;
    uint8_t extra_hi_val;
} DigitMap;

static DigitMap dm[] = {
    {&segs[46], &segs[45], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_VARIO_TENS
    {&segs[48], &segs[47], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_VARIO_UNITS
    {&segs[50], &segs[49], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_VARIO_DECIS
    {&segs[5], &segs[6], LCD_DIGIT_DISPLAY_MODE_INVERTED},   // LCD_DIGIT_TEMPERATURE_HUNDS
    {&segs[3], &segs[4], LCD_DIGIT_DISPLAY_MODE_INVERTED},   // LCD_DIGIT_TEMPERATURE_TENS
    {&segs[1], &segs[2], LCD_DIGIT_DISPLAY_MODE_INVERTED, 0x8},   // LCD_DIGIT_TEMPERATURE_UNITS
    {&segs[59], &segs[0], LCD_DIGIT_DISPLAY_MODE_INVERTED},   // LCD_DIGIT_TIME_HOURS_TENS
    {&segs[57], &segs[58], LCD_DIGIT_DISPLAY_MODE_INVERTED, 0x8},   // LCD_DIGIT_TIME_HOURS_UNITS
    {&segs[55], &segs[56], LCD_DIGIT_DISPLAY_MODE_INVERTED},   // LCD_DIGIT_TIME_MINUTES_TENS
    {&segs[53], &segs[54], LCD_DIGIT_DISPLAY_MODE_INVERTED},   // LCD_DIGIT_TIME_MINUTES_UNITS
    {&segs[42], &segs[43], LCD_DIGIT_DISPLAY_MODE_NORMAL | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_ALTITUDE_KILOS
    {&segs[40], &segs[41], LCD_DIGIT_DISPLAY_MODE_NORMAL | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET, 0x1},   // LCD_DIGIT_ALTITUDE_HUNDS
    {&segs[38], &segs[39], LCD_DIGIT_DISPLAY_MODE_NORMAL | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_ALTITUDE_TENS
    {&segs[36], &segs[37], LCD_DIGIT_DISPLAY_MODE_NORMAL | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_ALTITUDE_UNITS
    {&segs[28], &segs[27], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_SPEED_HUNDS
    {&segs[30], &segs[29], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_SPEED_TENS
    {&segs[32], &segs[31], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_SPEED_UNITS
    {&segs[34], &segs[33], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET},   // LCD_DIGIT_SPEED_DECIS
    {&segs[10], &segs[9], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_FLIGHT_DURATION_HOUR_TENS
    {&segs[12], &segs[11], LCD_DIGIT_DISPLAY_MODE_NORMAL, 0x8}, // LCD_DIGIT_FLIGHT_DURATION_HOUR_UNITS
    {&segs[14], &segs[13], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_FLIGHT_DURATION_MINUTE_TENS
    {&segs[16], &segs[15], LCD_DIGIT_DISPLAY_MODE_NORMAL}, // LCD_DIGIT_FLIGHT_DURATION_MINUTE_UNITS
    {&segs[21], &segs[20], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET}, // LCD_DIGIT_LD_RATIO_UNITS
    {&segs[23], &segs[22], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET, 0x1}, // LCD_DIGIT_LD_RATIO_DECIS
    {&segs[25], &segs[24], LCD_DIGIT_DISPLAY_MODE_INVERTED | LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET}, // LCD_DIGIT_LD_RATIO_TENS
};

void lcd_set_digit(LCDDigit d, uint8_t value) {
    uint8_t val_to_lo_normal[] = {
        0x5, // 0
        0x5, // 1
        0x6, // 2
        0x7, // 3
        0x7, // 4
        0x3, // 5
        0x3, // 6
        0x5, // 7
        0x7, // 8
        0x7, // 9
        0x0, // 0xa (blank)
        0x2, // 0xb (minus)
        0xf, // 0xc (full)
    };
    uint8_t val_to_lo_inverted[] = {
        0x5, // 0
        0x5, // 1
        0x3, // 2
        0x7, // 3
        0x7, // 4
        0x6, // 5
        0x6, // 6
        0x5, // 7
        0x7, // 8
        0x7, // 9
        0x0, // 0xa (blank)
        0x2, // 0xb (minus)
        0xf, // 0xc (full)
    };
    uint8_t val_to_hi_normal[] = {
        0xf, // 0
        0x0, // 1
        0xb, // 2
        0x9, // 3
        0x4, // 4
        0xd, // 5
        0xf, // 6
        0x8, // 7
        0xf, // 8
        0xd, // 9
        0x0, // 0xa (blank)
        0x0, // 0xb (minus)
        0xf, // 0xc (full)
    };
    uint8_t val_to_hi_inverted[] = {
        0xf, // 0
        0x0, // 1
        0xd, // 2
        0x9, // 3
        0x2, // 4
        0xb, // 5
        0xf, // 6
        0x1, // 7
        0xf, // 8
        0xb, // 9
        0x0, // 0xa (blank)
        0x0, // 0xb (minus)
        0xf, // 0xc (full)
    };
    if(value > sizeof(val_to_lo_normal)) {
        value = 0xb;
    }
    if(dm[d].mode & LCD_DIGIT_DISPLAY_MODE_INVERTED) {
        dm[d].lo->s = val_to_lo_inverted[value];
        dm[d].hi->s = val_to_hi_inverted[value];
    } else {
        dm[d].lo->s = val_to_lo_normal[value];
        dm[d].hi->s = val_to_hi_normal[value];
    }
    if(dm[d].mode & LCD_DIGIT_DISPLAY_MODE_LOW_OFFSET) {
        dm[d].lo->s <<= 1;
    }
    dm[d].lo->s += (value != LCD_CHAR_BLANK ? dm[d].extra_low_val: 0);
    dm[d].hi->s += (value != LCD_CHAR_BLANK ? dm[d].extra_hi_val: 0);
}

void lcd_display_refresh() {
    if ((HAL_GetTick() - last_backlight_ts) > 10000) {
        lcd_backlight_off();
    }
    spi_out_single_val(0xb0);
    spi_out_single_val(0x10);
    spi_out_single_val(0x00);
    for(uint8_t i = 0; i < sizeof(segs); i++) {
        spi_out_single_val(0x100 | segs[i].s);
    }
}

void lcd_wipe() {
   memset(segs, 0, sizeof(segs));
}

void lcd_full() {
   memset(segs, 0xf0, sizeof(segs));
}

#define PORTA_ENABLED_GPIOS (GPIO_PIN_7 | GPIO_PIN_15)
#define PORTB_ENABLED_GPIOS (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_5 | GPIO_PIN_7)

static void lcd_gpios_config() {
    gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTB_ENABLED_GPIOS);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTB_ENABLED_GPIOS);
    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTA_ENABLED_GPIOS);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTA_ENABLED_GPIOS);
}

void lcd_init() {
    lcd_gpios_config();
    // LCD Power on
    gpio_bit_set(GPIOB, GPIO_PIN_5);
    // Reset off
    gpio_bit_set(GPIOB, GPIO_PIN_0);
    delay_1ms(10);
    gpio_bit_reset(GPIOB, GPIO_PIN_0);
    delay_1ms(10);
    gpio_bit_set(GPIOB, GPIO_PIN_0);
    delay_1ms(10);
    lcd_init_frame();
    delay_1ms(10);
    lcd_wipe();
    delay_1ms(1);
    lcd_backlight_off();
    delay_1ms(1);
}

void lcd_suspend() {
    gpio_bit_reset(GPIOB, GPIO_PIN_5);
}

void lcd_backlight_on() {
    last_backlight_ts = HAL_GetTick();
    gpio_bit_set(GPIOB, GPIO_PIN_7);
}

void lcd_backlight_off() {
    gpio_bit_reset(GPIOB, GPIO_PIN_7);
}
