#include "gd32e23x.h"
#include "sysConfig.h"
#include <SEGGER_RTT.h>
#include <stdint.h>

system_t mcu;

//#define PORTA_ENABLED_GPIOS (GPIO_PIN_4 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_15)
#define PORTA_ENABLED_GPIOS (GPIO_PIN_7 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_15)
//#define PORTB_ENABLED_GPIOS (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define PORTB_ENABLED_GPIOS (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_5 | GPIO_PIN_7)
//#define PORTB_ENABLED_GPIOS (GPIO_PIN_5)

void gpios_config() {

    // PA3 is configured as USART RX
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_3);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);

    // SPI
    // gpio_af_set(GPIOA, GPIO_AF_0, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
    // gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
    // gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);

    gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTB_ENABLED_GPIOS);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTB_ENABLED_GPIOS);
    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTA_ENABLED_GPIOS);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTA_ENABLED_GPIOS);
}

void gpio_blink(uint32_t gpio_periph, uint32_t pin, uint32_t loops) {
    for (uint32_t i = 0; i < loops; i++) {
        gpio_bit_reset(gpio_periph, pin);
        delay_1ms(1);
        gpio_bit_set(gpio_periph, pin);
        delay_1ms(2);
    }
}

void pause() {
    for(uint32_t i = 0; i < 170; i++) {
        asm("nop");
    }
}

// Ugly bitbanging to mimic SPI comm on the right wires
void spi_out_single_val(uint8_t val){
    // enable NSS
    gpio_bit_reset(GPIOA, GPIO_PIN_15);
    pause();
    for(uint8_t i = 0; i < 8; i++) {
        if(val & (1 << (7 - i))) {
            gpio_bit_set(GPIOA, GPIO_PIN_7);
        } else {
            gpio_bit_reset(GPIOA, GPIO_PIN_7);
        }
        pause();
        gpio_bit_set(GPIOB, GPIO_PIN_1);
        pause();
        gpio_bit_reset(GPIOB, GPIO_PIN_1);
        pause();
    }
    // 9th bit?
    pause();
    gpio_bit_set(GPIOB, GPIO_PIN_1);
    pause();
    gpio_bit_reset(GPIOB, GPIO_PIN_1);
    pause();
    // disable NSS
    gpio_bit_set(GPIOA, GPIO_PIN_15);
    pause();
    pause();
}

void spi_out_vals(uint8_t *vals, uint8_t len) {
    for (uint8_t i = 0; i < len; i++) {
        spi_out_single_val(vals[i]);
    }
}

void lcd_init() {
  uint8_t seq[] = {0x17, 0x58, 0x08, 0x00, 0x40, 0x78, 0x2B, 0x30,
                   0x38, 0x52, 0x78, 0x50, 0x60, 0x52, 0x57};
  spi_out_vals(seq, sizeof(seq));
}

void lcd_draw() {
  uint8_t seq[] = {
      0x58, 0x08, 0x00, 0x80, 0x86, 0x87, 0x80, 0x80, 0x82, 0x80, 0x80,
      0x82, 0x87, 0x82, 0x87, 0x86, 0x87, 0x82, 0x87, 0x82, 0x85, 0x80,
      0x80, 0x80, 0x80, 0x87, 0x85, 0x87, 0x85, 0x81, 0x80, 0x80, 0x80,
      0x80, 0x80, 0x80, 0x87, 0x85, 0x82, 0x85, 0x87, 0x85, 0x87, 0x80,
      0x80, 0x80, 0x80, 0x86, 0x80, 0x80, 0x87, 0x82, 0x87, 0x82, 0x81,
      0x80, 0x82, 0x87, 0x82, 0x87, 0x86, 0x87, 0x80,
  };
  spi_out_vals(seq, sizeof(seq));
}

int main(void) {
    /* Init periph */
    coreStart(&mcu);
    gpios_config();
    // LCD Power on
    gpio_bit_set(GPIOB, GPIO_PIN_5);
    // Reset off
    gpio_bit_set(GPIOB, GPIO_PIN_0);
    delay_1ms(50);
    gpio_bit_reset(GPIOB, GPIO_PIN_0);
    delay_1ms(50);
    gpio_bit_set(GPIOB, GPIO_PIN_0);
    delay_1ms(40);
    lcd_init();
    delay_1ms(20);
    lcd_draw();
    delay_1ms(2);
    //gpio_bit_reset(GPIOA, GPIO_PIN_4);
    //gpio_bit_reset(GPIOA, GPIO_PIN_8);
    //gpio_bit_set(GPIOB, GPIO_PIN_6);
    gpio_bit_set(GPIOB, GPIO_PIN_7);
    delay_1ms(2);
    while (1) {
        lcd_draw();
        delay_1ms(500);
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
