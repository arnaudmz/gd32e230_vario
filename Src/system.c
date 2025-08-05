#include "system.h"

volatile static uint32_t delay;
volatile static uint32_t sysTickCntr;

static inline void rcu_config() {
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_PMU);
}

static inline void systick_config() {
    /* setup systick timer for 1000Hz interrupts */
    if (SysTick_Config(SystemCoreClock / 1000U)) {
        /* capture error */
        while (1);
    }
    /* configure the systick handler priority */
    NVIC_SetPriority(SysTick_IRQn, 0x00U);
}

void system_init() {
    rcu_config();
    systick_config();
}

void delay_1ms(uint32_t count) {
    delay = count;
    while (0U != delay) {
        //pmu_to_sleepmode(WFI_CMD);
        pmu_to_sleepmode(WFE_CMD);
    }
}

static inline void delay_decrement() {
    if (0U != delay){
        delay--;
    }
    sysTickCntr++;
}

uint32_t HAL_GetTick() {
    return sysTickCntr;
}

void SysTick_Handler() {
    delay_decrement();
}

void NMI_Handler() {
    while(1);
}

void HardFault_Handler() {
    /* if Hard Fault exception occurs, go to infinite loop */
    while(1);
}

void SVC_Handler() {
    /* if SVC exception occurs, go to infinite loop */
    while(1);
}

void PendSV_Handler() {
    /* if PendSV exception occurs, go to infinite loop */
    while(1);
}
