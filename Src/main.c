#include <gd32e23x.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include "sysConfig.h"
#include "lcd.h"
#include "temp_press.h"

system_t mcu;

#define PORTA_ENABLED_GPIOS (GPIO_PIN_8)

void gpios_config() {
    // PA3 is configured as USART RX
    // gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_3);
    // gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
    // gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);

    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTA_ENABLED_GPIOS);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTA_ENABLED_GPIOS);
    //gpio_bit_set(GPIOA, GPIO_PIN_8);
    //delay_1ms(10);
}

void gpio_blink(uint32_t gpio_periph, uint32_t pin, uint32_t loops) {
    for (uint32_t i = 0; i < loops; i++) {
        gpio_bit_reset(gpio_periph, pin);
        delay_1ms(1);
        gpio_bit_set(gpio_periph, pin);
        delay_1ms(2);
    }
}

int main(void) {
    /* Init periph */
    coreStart(&mcu);
    lcd_init();
    gpios_config();
    temp_press_init();
    int8_t val = -99;
    while (1) {
        // lcd_set_digit(LCD_DIGIT_SPEED_TENS, val < 0 ? LCD_CHAR_MINUS: LCD_CHAR_BLANK);
        // lcd_set_digit(LCD_DIGIT_SPEED_UNITS, abs(val/10));
        // lcd_set_digit(LCD_DIGIT_SPEED_DECIS, abs(val%10));
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, 1);
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, 8);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, 4);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, abs(val%10));
        // lcd_set_digit(LCD_DIGIT_TEMPERATURE_HUNDS, LCD_CHAR_MINUS);
        // lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, 2);
        // lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, 4);
        // lcd_display_refresh();
        temp_press_go();
        SEGGER_RTT_printf(0, "temp: %u.\r\n", last_temp);
        SEGGER_RTT_printf(0, "alt: %u.\r\n", last_alt);
        delay_1ms(1000);
        //gpio_bit_set(GPIOA, GPIO_PIN_8);
        //delay_1ms(100);
        //gpio_bit_reset(GPIOA, GPIO_PIN_8);
        val++;
        if (val > 99) {
            val = -99;
        }
        //c = (c << 1) | 1;
        //if(c > 0xf) {
        //    c = 0;
        //    i++;
        //    if (i == 52) {
        //        i = 45;
        //        lcd_wipe();
        //    }
        //}
        //chars[i] = c;
        //gpio_bit_set(GPIOB, GPIO_PIN_7);
        //delay_1ms(500);
        //gpio_bit_reset(GPIOB, GPIO_PIN_7);
        //SEGGER_RTT_printf(0, "trololo: %u.\r\n", 12345);
    }
}

//
// 1ms tick ISR
//
void SysTick_Handler(void) {
    delay_decrement();
}

//
// USART DMA RX ISR
//
void DMA_Channel3_4_IRQHandler(void) {
    if (dma_flag_get(DMA_CH3, DMA_INTF_FTFIF) == SET) {
        dma_flag_clear(DMA_CH3, DMA_INTF_FTFIF);
        dma_channel_disable(DMA_CH3);
    }
}

//
// USART DMA TX ISR
//
void DMA_Channel1_2_IRQHandler(void) {
    if (dma_flag_get(DMA_CH2, DMA_INTF_FTFIF) == SET) {
        dma_flag_clear(DMA_CH2, DMA_FLAG_G);
        dma_channel_disable(DMA_CH2);
    }
}
