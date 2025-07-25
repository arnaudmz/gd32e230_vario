#include "gps.h"

#define GPIO_POWER GPIO_PIN_8

#define USART1_RDATA_ADDRESS      ((uint32_t)&USART_RDATA(USART1))

uint8_t gps_buffer[1200];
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
    rcu_periph_clock_enable(RCU_DMA);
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

static void arm_dma() {
    gps_buffer_has_content = 0;
    dma_parameter_struct dma_init_struct;
    dma_deinit(DMA_CH4);
    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_init_struct.memory_addr = (uint32_t)gps_buffer;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_init_struct.number = sizeof(gps_buffer) - 1;
    dma_init_struct.periph_addr = USART1_RDATA_ADDRESS;
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init(DMA_CH4, &dma_init_struct);

    dma_circulation_disable(DMA_CH4);
    dma_memory_to_memory_disable(DMA_CH4);

    dma_channel_enable(DMA_CH4);
    usart_dma_receive_config(USART1, USART_DENR_ENABLE);
    nvic_irq_enable(DMA_Channel3_4_IRQn, 0U);
    dma_interrupt_enable(DMA_CH4, DMA_INT_FLAG_HTF);
}

bool gps_gather_next_frame() {
    static bool is_dma_armed = false;
    if (!is_dma_armed) {
        arm_dma();
        is_dma_armed = true;
    }
    if (!gps_buffer_has_content) {
        return false;
    }
    is_dma_armed = false;
    gps_buffer_len =
        (sizeof(gps_buffer) - 1) - dma_transfer_number_get(DMA_CH4);
    //SEGGER_RTT_printf(0, "Got %u bytes\n", gps_buffer_len);
    gps_buffer[gps_buffer_len] = 0;
    //SEGGER_RTT_printf(0, "\n***%s***\n",gps_buffer);
    return true;
}

void USART1_IRQHandler(void) {
    if(RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_IDLE)){
        usart_interrupt_flag_clear(USART1, USART_INT_FLAG_IDLE);
        usart_interrupt_disable(USART1,USART_INT_IDLE);
        gps_buffer_has_content = 1;
    }
}

void DMA_Channel3_4_IRQHandler(void) {
    if(dma_interrupt_flag_get(DMA_CH4, DMA_INT_FLAG_HTF)){
        dma_interrupt_flag_clear(DMA_CH4, DMA_INT_FLAG_HTF);
        usart_interrupt_enable(USART1,USART_INT_IDLE);
    }
}
