#include "adc.h"
#include "gd32e23x_adc.h"
#include "utils.h"

#define BOARD_ADC_CHANNEL               ADC_CHANNEL_6
#define ADC_GPIO_PORT                   GPIOA
#define ADC_GPIO_PIN                    GPIO_PIN_6

void adc_init() {
    rcu_periph_clock_enable(RCU_ADC);
    rcu_adc_clock_config(RCU_ADCCK_APB2_DIV6);

    gpio_mode_set(ADC_GPIO_PORT, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, ADC_GPIO_PIN);
    /* ADC contineous function enable */
    adc_special_function_config(ADC_CONTINUOUS_MODE, DISABLE);
    /* ADC trigger config */
    adc_external_trigger_source_config(ADC_REGULAR_CHANNEL, ADC_EXTTRIG_REGULAR_NONE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC_DATAALIGN_RIGHT);
    /* ADC channel length config */
    adc_channel_length_config(ADC_REGULAR_CHANNEL, 1U);

    /* ADC regular channel config */
    adc_regular_channel_config(0U, BOARD_ADC_CHANNEL, ADC_SAMPLETIME_55POINT5);
    adc_external_trigger_config(ADC_REGULAR_CHANNEL, ENABLE);

    /* ADC resolusion 6B */
    adc_resolution_config(ADC_RESOLUTION_12B);

    /* enable ADC interface */
    adc_enable();
    delay_1ms(1U);
    /* ADC calibration and reset calibration */
    adc_calibration_enable();
}

void adc_suspend() {
    adc_disable();
    rcu_periph_clock_disable(RCU_ADC);
}

BatLevel adc_compute() {
    adc_software_trigger_enable(ADC_REGULAR_CHANNEL);
    adc_flag_clear(ADC_FLAG_EOC);
    while(SET != adc_flag_get(ADC_FLAG_EOC));
    uint32_t val = ADC_RDATA;
    //SEGGER_RTT_printf(0, "ADC: %d\n", val);
    if(val < 2300) {
        return BAT_LEVEL_0_25;
    }
    if(val < 2363) {
        return BAT_LEVEL_25_50;
    }
    if(val < 2440) {
        return BAT_LEVEL_50_75;
    }
    return BAT_LEVEL_75_100;
}
