/*!
    \file  main.c
    \brief Firmware for template project
*/

/**
 * @todo
 *
 */

#include "gd32e23x.h"
#include "sysConfig.h"
#include <SEGGER_RTT.h>
#include <stdint.h>

system_t mcu;

#define PORTA_ENABLED_GPIOS (GPIO_PIN_0  | GPIO_PIN_4 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_15)
#define PORTB_ENABLED_GPIOS (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

void gpios_config() {
    gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTB_ENABLED_GPIOS);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTB_ENABLED_GPIOS);
    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTA_ENABLED_GPIOS);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTA_ENABLED_GPIOS);
}

void gpio_blink(uint32_t gpio_periph, uint32_t pin, uint32_t loops) {
    for (uint32_t i = 0; i < loops; i++) {
        gpio_bit_set(gpio_periph, pin);
        delay_1ms(1);
        gpio_bit_reset(gpio_periph, pin);
        delay_1ms(2);
    }
}

int main(void) {
    /* Init periph */
    coreStart(&mcu);
    gpios_config();
    gpio_bit_set(GPIOB, GPIO_PIN_5);
    gpio_bit_reset(GPIOB, GPIO_PIN_0);
    delay_1ms(10);
    gpio_bit_set(GPIOB, GPIO_PIN_0);
    while (1) {
        gpio_blink(GPIOA, GPIO_PIN_7, 3);
        gpio_blink(GPIOB, GPIO_PIN_0, 4);
        gpio_blink(GPIOA, GPIO_PIN_8, 5);
        gpio_blink(GPIOB, GPIO_PIN_1, 6);
        gpio_blink(GPIOA, GPIO_PIN_15, 7);
        delay_1ms(50);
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
