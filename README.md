# HW

## CPU
### GPIO

- [PA0]  → Button Left
- [PA1]  → Button Right
- [PA2]  → GPS TX
- [PA3]  → GPS RX
- [PA4]  → ?
- [PA5]  → TC4056-6 (STDBY)
- [PA6]  → TC4056-8 (CE) + ADC
- [PA7]  → [LCD_P5] → SPI LCD MOSI
- [PA8]  → External Power Switch for GPS
- [PA9]  → ?
- [PA10] → ?
- [PA11] → I2C1 SCL Temperature / Pressure / Altitude
- [PA12] → I2C1 SDA Temperature / Pressure / Altitude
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
- [PB7]  → [LCD P11] → LCD Backlight (after LCD is ON)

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

### Segments

- 0: time hours tens hi
- 1: temperature units low + °C indicator
- 2: temperature units hi
- 9: flight duration hour tens hi
- 10: flight duration hour tens lo
- 11: flight duration hour units hi
- 12: flight duration hour units lo + :
- 13: flight duration minute tens hi
- 14: flight duration minute tens lo
- 15: flight duration minute units hi
- 16: flight duration minute units lo
- 44: lines + units of 5th number fields
- 45: speed tens hi
- 46: speed tens low
- 47: speed units hi
- 48: speed units low
- 49: speed dec hi
- 50: speed dec low + UTC
- 51: KHM MPH ↑↓
- 52: battery level
- 53: time minutes units low
- 54: time minutes units hi
- 55: time minutes tens low
- 56: time minutes tens hi
- 57: time hours units low
- 58: time hours units hi
- 59: time hours tens low

## Battery Voltage and Charging
### GPIO
- [PA5] → TC4056-6, (STDBY: 0 = charged, 1 = not charged)
- [PB3] → TC4056-7, (CHRG: 0 = charging, 1 = not charging)
- [PA6] → TC4056-8, (CE: 1 = enabled, 0 = disabled) → Divider for ADC

### ADC values

- 3600 mV → 2255
- 3750 mV → 2300 (25%)
- 3840 mV → 2363 (50%)
- 3980 mV → 2440 (75%)
- 4200 mV → 2585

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
- [PA8] Power Switch (0: OFF, 1: ON)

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
## TODO
- [X] Deal with negative altitudes or temperatures
- [X] Display ↓ and ↑ arrows in vario
- [X] Buttons
- [X] Power Consumption is sleep state
- [X] Stop / Start
- [X] USART handling
- [X] GPS Parsing
- [X] Flight Start/Stop
- [X] Battery level
- [X] Graceful Startup
- [~] Power consumption in runtime (40 mA!)
- [~] Try WFE/WFI in delay_1ms (to test)
- [X] Charging mode
- [ ] Tilt (what usage?)
- [X] use DMA for USART reading
- [X] Compute and display L/D ratio
- [X] TimeZone setting
