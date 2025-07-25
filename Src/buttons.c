#include "buttons.h"
#include "gd32e23x.h"
#include "gd32e23x_exti.h"
#include "gd32e23x_gpio.h"
#include "gd32e23x_misc.h"
#include "system.h"
#include <stdint.h>

void buttons_init() {
    gpio_mode_set(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO_PIN_0 | GPIO_PIN_1);
    gpio_mode_set(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO_PIN_4);
    nvic_irq_enable(EXTI0_1_IRQn, 0U);
    nvic_irq_enable(EXTI4_15_IRQn, 0U);
    syscfg_exti_line_config(EXTI_SOURCE_GPIOA, EXTI_SOURCE_PIN0);
    syscfg_exti_line_config(EXTI_SOURCE_GPIOA, EXTI_SOURCE_PIN1);
    syscfg_exti_line_config(EXTI_SOURCE_GPIOB, EXTI_SOURCE_PIN4);
    exti_init(EXTI_0, EXTI_INTERRUPT, EXTI_TRIG_BOTH);
    exti_init(EXTI_1, EXTI_INTERRUPT, EXTI_TRIG_BOTH);
    exti_init(EXTI_4, EXTI_INTERRUPT, EXTI_TRIG_BOTH);
    exti_interrupt_flag_clear(EXTI_0);
    exti_interrupt_flag_clear(EXTI_1);
    exti_interrupt_flag_clear(EXTI_4);
}
void buttons_suspend() {
    nvic_irq_disable(EXTI0_1_IRQn);
    nvic_irq_disable(EXTI4_15_IRQn);
    exti_deinit();
}

ButtonEvent last_button_ev;

ButtonEvent buttons_get_event() {
  ButtonEvent ev = last_button_ev;
  //SEGGER_RTT_printf(0,"ev : %d\n", ev);
  last_button_ev = BUTTON_EVENT_NONE;
  return ev;
}

void EXTI0_1_IRQHandler(void) {
    static uint8_t last_left_position = 0;
    static uint8_t last_right_position = 1;
    static uint32_t last_left_change_ts = 0;
    static uint32_t last_right_change_ts = 0;
    uint32_t now = HAL_GetTick();
    uint8_t b;
    if(RESET != exti_interrupt_flag_get(EXTI_0)) {
        b = gpio_input_bit_get(GPIOA, GPIO_PIN_0);
        //SEGGER_RTT_printf(0,"[%u]: button 0: %u\n", now, b);
        if (b != last_left_position && ((now - last_left_change_ts) > 30)) {
            last_button_ev = (b == SET) ? BUTTON_EVENT_LEFT_PRESS : BUTTON_EVENT_LEFT_RELEASE;
            last_left_change_ts = now;
            last_left_position = b;
            //SEGGER_RTT_printf(0,"[%u]: button 0 ev : %d\n", now, last_button_ev);
        }
        exti_interrupt_flag_clear(EXTI_0);
    } else {
        b = gpio_input_bit_get(GPIOA, GPIO_PIN_1);
        //SEGGER_RTT_printf(0,"[%u]: button 1: %u\n", now, b);
        if (b != last_right_position && ((now - last_right_change_ts) > 30)) {
            last_button_ev = (b == SET) ? BUTTON_EVENT_RIGHT_PRESS : BUTTON_EVENT_RIGHT_RELEASE;
            last_right_change_ts = now;
            last_right_position = b;
            //SEGGER_RTT_printf(0,"[%u]: button 1 ev : %d\n", now, last_button_ev);
        }
        exti_interrupt_flag_clear(EXTI_1);
    }
}

void EXTI4_15_IRQHandler(void) {
    SEGGER_RTT_printf(0,"tilt\n");
    exti_interrupt_flag_clear(EXTI_4);
}
