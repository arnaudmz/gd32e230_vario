file build/gd32_vario.elf
target extended-remote :3333
#set remote hardware-watchpoint-limit 2
#break qmp6988_init
mon reset halt

