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
    temp_press_go();
    int32_t alt = last_alt;
    while (1) {
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, 1);
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, 8);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, 4);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, abs(val%10));
        temp_press_go();
        int32_t new_alt = alt * 9 / 10 + last_alt / 10;
        int32_t delta_alt = (new_alt/10 - alt/10);
        //SEGGER_RTT_printf(0, "alt: %u, last: %u, new: %u, delta: %d\n", alt, last_alt, new_alt, delta_alt);
        alt = new_alt;
        lcd_set_digit(LCD_DIGIT_SPEED_TENS, delta_alt < 0 ? LCD_CHAR_MINUS: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_UNITS, abs(delta_alt/10));
        lcd_set_digit(LCD_DIGIT_SPEED_DECIS, abs(delta_alt%10));
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, last_temp/1000);
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (last_temp/100)%10);
        lcd_display_refresh();
        delay_1ms(860);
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
