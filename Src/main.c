#include <gd32e23x.h>
#include <SEGGER_RTT.h>
#include <stdint.h>
#include "gd32e23x_gpio.h"
#include "sysConfig.h"
#include "lcd.h"
#include "gps.h"
#include "temp_press.h"

system_t mcu;

static void shutdown() {
    pmu_wakeup_pin_enable(PMU_WAKEUP_PIN0);
    lcd_suspend();
    gps_suspend();
    // rcu_periph_clock_disable(RCU_GPIOA);
    // rcu_periph_clock_disable(RCU_GPIOB);
    // rcu_periph_clock_disable(RCU_GPIOC);
    // rcu_periph_clock_disable(RCU_I2C1);
    pmu_to_standbymode();
}

int main(void) {
    /* Init periph */
    coreStart(&mcu);
    lcd_init();
    gps_init();
    temp_press_init();
    temp_press_go();
    int32_t alt = last_alt;
    while (1) {
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_TENS, 1);
        // lcd_set_digit(LCD_DIGIT_TIME_HOURS_UNITS, 8);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_TENS, 4);
        // lcd_set_digit(LCD_DIGIT_TIME_MINUTES_UNITS, abs(val%10));
        gps_wait_for_next_frame();
        temp_press_go();
        int32_t new_alt = alt * 9 / 10 + last_alt / 10;
        int32_t delta_alt = (new_alt/10 - alt/10);
        ////SEGGER_RTT_printf(0, "alt: %u, last: %u, new: %u, delta: %d\n", alt, last_alt, new_alt, delta_alt);
        alt = new_alt;
        lcd_set_digit(LCD_DIGIT_SPEED_TENS, delta_alt < 0 ? LCD_CHAR_MINUS: LCD_CHAR_BLANK);
        lcd_set_digit(LCD_DIGIT_SPEED_UNITS, abs(delta_alt/10));
        lcd_set_digit(LCD_DIGIT_SPEED_DECIS, abs(delta_alt%10));
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_TENS, last_temp/1000);
        lcd_set_digit(LCD_DIGIT_TEMPERATURE_UNITS, (last_temp/100)%10);
        lcd_display_refresh();
        //delay_1ms(860);
        //uint8_t p0 = gpio_input_bit_get(GPIOA, GPIO_PIN_0);
        //uint8_t p1 = gpio_input_bit_get(GPIOA, GPIO_PIN_1);
        //SEGGER_RTT_printf(0, "p0: %u, p1: %u\n", p0, p1);
        //if(p0 == SET){
        //    shutdown();
        //}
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
