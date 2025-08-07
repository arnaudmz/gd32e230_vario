#include "config.h"
#include "gd32e23x_fmc.h"

// last 1k bytes (1 page) of Flash are reserved for configuration
#define FMC_PAGE_SIZE ((uint16_t) 0x400U)
#define CONFIG_ADDR ((uint32_t)0x08000000 + 0x10000 - FMC_PAGE_SIZE)

Config config = {
    1,
    120,
};

static void config_erase_page() {
    fmc_unlock();
    fmc_flag_clear(FMC_FLAG_END | FMC_FLAG_WPERR | FMC_FLAG_PGERR);
    fmc_page_erase(CONFIG_ADDR);
    fmc_flag_clear(FMC_FLAG_END | FMC_FLAG_WPERR | FMC_FLAG_PGERR);
    fmc_lock();
}

void config_save() {
    config_erase_page();
    fmc_unlock();
    uint32_t flash_ptr = CONFIG_ADDR;
    uint32_t *data_ptr = (uint32_t *) &config;
    do {
        fmc_state_enum s = fmc_word_program(flash_ptr, *data_ptr);
        //SEGGER_RTT_printf(0, "writing 0x%x, data: 0x%x, s: %d\n", flash_ptr, *data_ptr, s);
        fmc_flag_clear(FMC_FLAG_END | FMC_FLAG_WPERR | FMC_FLAG_PGERR);
        flash_ptr += 4;
        data_ptr += 4;
    } while (data_ptr < (((uint32_t)&config) + sizeof(config)));

    /* lock the main FMC after the program operation */
    fmc_lock();
}
static void config_dump() {
    //SEGGER_RTT_printf(0, "config size: %dB\n", sizeof(config));
    //SEGGER_RTT_printf(0, "config version %d\n  - utc offset: %d minutes\n",
    //                  config.version, config.utc_offset_minutes);
}

void config_init() {
    memcpy(&config, (const void *) CONFIG_ADDR, sizeof(config));
    //config_dump();
}

Config *config_get() {
    return &config;
}
