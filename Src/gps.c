#include "gps.h"
#include "gd32e23x_usart.h"

#define GPIO_POWER GPIO_PIN_8

#define USART1_RDATA_ADDRESS      ((uint32_t)&USART_RDATA(USART1))

uint8_t gps_buffer[256];
uint32_t gps_buffer_len = 0;
uint32_t gps_buffer_has_content = 0;

static void gps_gpios_config() {
    // PA3 is configured as USART RX
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_3);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_3);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_10MHZ, GPIO_PIN_3);

    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_POWER);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_POWER);

    // Enable external power to switch the GPS on
    gpio_bit_reset(GPIOA, GPIO_POWER);
}

static void gps_usart_init() {
    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART1);
    /* USART configure */
    usart_deinit(USART1);
    usart_baudrate_set(USART1, 115200U);
    usart_receive_config(USART1, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART1, USART_TRANSMIT_DISABLE);
    usart_enable(USART1);
}

void gps_init() {
    gps_gpios_config();
}

void gps_start() {
    nvic_irq_enable(USART1_IRQn, 0);
    gps_usart_init();
    // Enable external power to switch the GPS on
    gpio_bit_set(GPIOA, GPIO_POWER);
}

void gps_suspend() {
    usart_disable(USART1);
    gpio_bit_reset(GPIOA, GPIO_PIN_8);
}

uint8_t first_byte;
uint8_t valid_cur_buf;

void gps_wait_for_next_frame() {
    first_byte = 1;
    valid_cur_buf = 0;
    usart_interrupt_enable(USART1,USART_INT_RBNE);
    while(!gps_buffer_has_content);
    gps_buffer[gps_buffer_len] = 0;
    gps_buffer_has_content = 0;
    gps_buffer_len = 0;
}

uint8_t start_buf[6];
uint8_t cur_buf_len;

void USART1_IRQHandler(void) {
    if(RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE)){
        if (first_byte == 1) {
            usart_interrupt_enable(USART1,USART_INT_IDLE);
            first_byte = 0;
        }
        uint8_t c = usart_data_receive(USART1);
        if (c == '$') {
            start_buf[0] = c;
            cur_buf_len = 1;
            valid_cur_buf = 0;
            return;
        }
        if (!valid_cur_buf) {
            if (cur_buf_len < 6) {
                start_buf[cur_buf_len++] = c;
            }
            if (cur_buf_len == 6) {
                if ((start_buf[1] == 'G' && start_buf[2] == 'N' &&
                     start_buf[3] == 'R' && start_buf[4] == 'M' &&
                     start_buf[5] == 'C') ||
                    (start_buf[1] == 'G' && start_buf[2] == 'N' &&
                     start_buf[3] == 'G' && start_buf[4] == 'G' &&
                     start_buf[5] == 'A')) {
                    if((gps_buffer_len + 6) < sizeof(gps_buffer)) {
                        memcpy(&gps_buffer[gps_buffer_len], start_buf, 6);
                        gps_buffer_len += 6;
                        valid_cur_buf = 1;
                    }
                }
            }
            return;
        }
        /* receive data */
        if(gps_buffer_len < sizeof(gps_buffer) - 1) {
            gps_buffer[gps_buffer_len++] = c;
        }
    }
    if(RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_IDLE)){
        usart_interrupt_flag_clear(USART1, USART_INT_FLAG_IDLE);
        usart_interrupt_disable(USART1,USART_INT_IDLE);
        usart_interrupt_disable(USART1,USART_INT_RBNE);
        gps_buffer_has_content = 1;
    }
}
