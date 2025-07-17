# HW

## CPU
### GPIO

- [PA0]  → Button Left
- [PA1]  → Button Right
- [PA2]  → GPS TX
- [PA3]  → GPS RX
- [PA4]  → ?
- [PA5]  → TC4056-6 (STDBY)
- [PA6]  → TC4056-8 (CE)
- [PA7]  → [LCD_P5] → SPI LCD MOSI
- [PA8]  → [LCD_P3][LCD_P6]
- [PA9]  → ?
- [PA10] → ?
- [PA11] → ?
- [PA12] → ?
- [PA13] → SWDIO
- [PA14] → SWCLK
- [PA15] → [LCD_P8] → SPI LCD NSS
- [PB0]  → [LCD_P9] → LCD RESET ?
- [PB1]  → [LCD_P4] → SPI LCD CLK
- [PB2]  (N/A)
- [PB3]  → TC4056-7 (CHRG)
- [PB4]  → TILT sensor
- [PB5]  → [LCD_P12] → LCD ON/OFF
- [PB6]  →
- [PB7]  → LCD Backlight (after LCD is ON)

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
- Pin 4: [PB1] SPI Clock
- Pin 5: [PA7] SPI MOSI
- Pin 6: [PA8] (wired with 3)
- Pin 7: GND
- Pin 8: [PA15] SPI LCD NSS
- Pin 9: [PB0] RESET (0 when off, 1 during 50ms, then 0 during 50 ms, then 1 forever)
- Pin 10: Command/Data? (0: command, 1: data) (same as 2?)
- Pin 11: [PB7] (via MOSFET) LCD Backlight
(- Pin 11: INIT? (0 at boot, 1 during RESET + command mode frame + first data frame, 0 in data mode))
- Pin 12: [PB5] ON/OFF? (0: off, 1: on)

LCD Power: [PB5]
Backlight: [PB7]

### Dump (Pulseview)
Dump-boot-full
- A0: Pin 3-6
- D0: Pin 10 (C/D)
- D1: Pin 5 (SPI MOSI)
- D2: Pin 4 (SPI Clock)
- D3: Pin 8 (SPI NSS)
- D4: Pin 9 (Reset)
- D5: Pin 11 (Init)
- D6: Pin 12 (ON/OFF)
- D7: Pin 2 (C/D)

Warning : SPI is 9 bits!!!

## Battery Charging
### GPIO
- [PA5] → TC4056-6, (STDBY: 0 = charged, 1 = not charged)
- [PB3] → TC4056-7, (CHRG: 0 = charging, 1 = not charging)
- [PA6] → TC4056-8, (CE: 1 = enabled, 0 = disabled)

TODO: GPIO for ADC for batt level

## Buttons
### GPIO
- [PA0] → Left button (Wakeup)
- [PA1] → Right button


## Tilt Sensor
### GPIO
- [PB4] → Tilt sensor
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
