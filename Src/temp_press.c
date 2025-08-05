#include "temp_press.h"
#include <stdint.h>

#define I2C1_SLAVE_ADDRESS (0x76 << 1)
#define HP293N_ADC_FULL_RES 0b01000000
#define HP293N_GET_TEMP_ALT 0x11

typedef union {
    uint8_t bytes[4];
    int32_t value;
} PackedInt32;

int32_t last_temp;
int32_t last_alt;

static void temp_press_gpios_config(void) {
    /* I2C1 GPIO ports */
    /* connect PA11 to I2C1_SCL */
    gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_11);
    /* connect PA12 to I2C1_SDA */
    gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_12);
    /* configure GPIO pins of I2C1 */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_11);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO_PIN_11);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_12);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO_PIN_12);
}

static void i2c_config(void) {
    /* configure I2C1 clock */
    i2c_clock_config(I2C1, 100000, I2C_DTCY_2);
    /* configure I2C1 address */
    i2c_mode_addr_config(I2C1, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, I2C1_SLAVE_ADDRESS);
    /* enable I2C1 */
    i2c_enable(I2C1);
    /* enable acknowledge */
    i2c_ack_config(I2C1, I2C_ACK_ENABLE);
}

void temp_press_init() {
    rcu_periph_clock_enable(RCU_I2C1);
    temp_press_gpios_config();
    i2c_config();
}

static void i2c_send_cmd(uint8_t cmd) {
    /* wait until I2C bus is idle */
    while(i2c_flag_get(I2C1, I2C_FLAG_I2CBSY));
    /* send a start condition to I2C bus */
    i2c_start_on_bus(I2C1);
    /* wait until SBSEND bit is set */
    while(!i2c_flag_get(I2C1, I2C_FLAG_SBSEND));
    /* send slave address to I2C bus */
    i2c_master_addressing(I2C1, I2C1_SLAVE_ADDRESS, I2C_TRANSMITTER);
    /* wait until ADDSEND bit is set */
    while(!i2c_flag_get(I2C1, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    i2c_flag_clear(I2C1, I2C_FLAG_ADDSEND);
    /* wait until the transmit data buffer is empty */
    while(!i2c_flag_get(I2C1, I2C_FLAG_TBE));
    // call ADV
    i2c_data_transmit(I2C1, cmd);
    /* wait until the TBE bit is set */
    while(!i2c_flag_get(I2C1, I2C_FLAG_TBE));
    /* send a stop condition to I2C bus */
    i2c_stop_on_bus(I2C1);
    while(I2C_CTL0(I2C1) & I2C_CTL0_STOP);
}

void i2c_read_bytes(uint8_t *b, uint8_t len) {
    i2c_ackpos_config(I2C1, I2C_ACKPOS_NEXT);
    /* wait until I2C bus is idle */
    while(i2c_flag_get(I2C1, I2C_FLAG_I2CBSY));
    /* send a start condition to I2C bus */
    i2c_start_on_bus(I2C1);
    /* wait until SBSEND bit is set */
    while(!i2c_flag_get(I2C1, I2C_FLAG_SBSEND));
    /* send slave address to I2C bus */
    i2c_master_addressing(I2C1, I2C1_SLAVE_ADDRESS, I2C_RECEIVER);
    /* disable ACK before clearing ADDSEND bit */
    //i2c_ack_config(I2C1, I2C_ACK_DISABLE);
    /* wait until ADDSEND bit is set */
    while(!i2c_flag_get(I2C1, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    i2c_flag_clear(I2C1, I2C_FLAG_ADDSEND);
    for (uint8_t i = 0; i < len; i++) {
        if (i == len - 3) {
            /* Wait until the last data byte is received into the shift register */
            while(!i2c_flag_get(I2C1, I2C_FLAG_BTC));
            i2c_ack_config(I2C1, I2C_ACK_DISABLE);
        }
        /* wait until the RBNE bit is set */
        while(!i2c_flag_get(I2C1, I2C_FLAG_RBNE));
        /* read a data from I2C_DATA */
        b[i] = i2c_data_receive(I2C1);
    }
    /* send a stop condition to I2C bus */
    i2c_stop_on_bus(I2C1);
    /* wait until stop condition generate */
    while(I2C_CTL0(I2C1) & I2C_CTL0_STOP);
    i2c_ackpos_config(I2C1, I2C_ACKPOS_CURRENT);
    /* enable acknowledge */
    i2c_ack_config(I2C1, I2C_ACK_ENABLE);
}

uint32_t last_conv_ts;

void temp_press_start_adc_conv() {
    last_conv_ts = HAL_GetTick();
    i2c_send_cmd(HP293N_ADC_FULL_RES);
}

void temp_press_get_values() {
    PackedInt32 temp, alt;
    uint8_t data[6];
    // Wait for data readiness
    while ((HAL_GetTick() - last_conv_ts) < 140);
    // Gather temperature and altitude
    i2c_send_cmd(HP293N_GET_TEMP_ALT);
    // STEP THREE: GATHER DATA
    i2c_read_bytes(data, 6);
    temp.bytes[0] = data[2];
    temp.bytes[1] = data[1];
    temp.bytes[2] = data[0];
    temp.bytes[3] = (data[0] == 0xff) ? 0xff : 0;
    alt.bytes[0] = data[5];
    alt.bytes[1] = data[4];
    alt.bytes[2] = data[3];
    alt.bytes[3] = (data[3] == 0xff) ? 0xff : 0;
    last_temp = temp.value - 75;
    last_alt = alt.value;
}
