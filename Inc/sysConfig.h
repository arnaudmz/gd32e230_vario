/*!
    \file  sysConfig.h
    \brief System and peripherial configuration
*/

#include "gd32e23x.h"
#include "systick.h"


/*!
    \brief      configure the different system clocks
    \param[in]  none
    \param[out] none
    \retval     none
*/
static inline void rcu_config() {
    /* enable GPIO clocks */
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_PMU);
}

/*!
    \brief      config all system modules
    \param[in]  p: pointer to system data struct
    \param[out] none
    \retval     none
*/
static inline void coreStart() {
    /* init system data */
    //p->uart_baud = 115200U;
    /* enable peripherial */
    rcu_config();
    //nvic_config();
    systick_config();
    //gpio_config();
    //uart_dma_config(p);
    /* start peripherial */
    //usart_dma_startRx((uint32_t)&p->rdc_rx_buff, sizeof(p->rdc_rx_buff));
}
