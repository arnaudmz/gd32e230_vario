#include "gps.h"

#define PORTA_ENABLED_GPIOS (GPIO_PIN_8)

void gps_init() {
    // PA3 is configured as USART RX
    // gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_3);
    // gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
    // gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);

    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, PORTA_ENABLED_GPIOS);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, PORTA_ENABLED_GPIOS);
    gpio_bit_set(GPIOA, GPIO_PIN_8);
}

void gps_suspend() {
    gpio_bit_reset(GPIOA, GPIO_PIN_8);
}
