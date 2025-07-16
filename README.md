# HW

## SWD
### GPIO (don't use!!)
- [PA13] → SWDIO
- [PA14] → SWCLK

## LCD

### GPIO

LCD connector PIN Numbers also match the markings on the PCB

- Pin 1: Nothing (always 0)
- Pin 2: Command/Data? (0: command, 1: data) (same as 10?)
- Pin 3: [PA8] (wired with 6)
- Pin 4: [PB1] SPI1 Clock
- Pin 5: [PA7] SPI MOSI
- Pin 6: (wired with 3)
- Pin 7: GND
- Pin 8: [PA15] SPI LCD CS
- Pin 9: [PB0] RESET (0 when off, 1 during 50ms, then 0 during 50 ms, then 1 forever)
- Pin 10: Command/Data? (0: command, 1: data) (same as 2?)
- Pin 11: INIT? (0 at boot, 1 during RESET + command mode frame + first data frame, 0 in data mode)
- Pin 12: [PB5] ON/OFF? (0: off, 1: on)

LCD Power: [PB5]
Backlight: [PB7]

### Dump (Pulseview)
Dump-boot-full
- A0: Pin 3-6
- D0: Pin 10 (C/D)
- D1: Pin 5 (MOSI)
- D2: Pin 4 (Clock)
- D3: Pin 8 (CS)
- D4: Pin 9 (Reset)
- D5: Pin 11 (Init)
- D6: Pin 12 (ON/OFF)
- D7: Pin 2 (C/D)

## Battery Charging
### GPIO
- [PA5] → TC4056-6
- [PB3] → TC4056-7

TODO: GPIO for ADC for batt level

## Buttons
### GPIO
- [PA0] → Left button (Wakeup)
- [PA1] → Right button


## Tilt Sensor
### GPIO
TODO: TBD
Model: YTJM-CGQ16.25TP ?

## GPS

### Settings
  115200 8N1

### GPIO
- [PA3] RX from CPU perspective: pink wire
- [PA2] TX from CPU perspective (unused)

### Packet dump
```

CC1167Q
PN N/A
SN N/A
HWVer N/A
FWVer N1000R3.52.1.3269Build15172
Copyright (c), ICOE(Shanghai) Technologies Co.,Ltd.
All rights reserved.
$GNRMC,,V,0000.00000,N,00000.00000,E,0.000,0.000,000000,,,N,V*0C
$GNGGA,,0000.00000,N,00000.00000,E,0,00,0.000,0.0,M,0.0,M,,*6D
$GNGLL,0000.00000,N,00000.00000,E,,V,N*41
$GNGSA,A,1,,,,,,,,,,,,,0.000,0.000,0.000,1*33
$GNGSA,A,1,,,,,,,,,,,,,0.000,0.000,0.000,4*36
$GNGSA,A,1,,,,,,,,,,,,,0.000,0.000,0.000,2*30
$GNGSA,A,1,,,,,,,,,,,,,0.000,0.000,0.000,3*31
$GPGSV,1,1,0,1*54
$GBGSV,1,1,0,1*46
$GLGSV,1,1,0,1*48
$GAGSV,1,1,0,7*43
```
