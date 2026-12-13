# ESP32-S3 with ST7789 Display Wiring Guide

This is the most advanced board, featuring the ESP32-S3 microcontroller with dual-core processing, native USB support, and multiple wireless capabilities.

## Components

- **MCU**: ESP32-S3 (dual-core, USB native support)
- **Display**: ST7789 SPI TFT LCD with RGB-BGR color order (240x240)
- **Touchscreen**: XPT2046 support is disabled in this board profile
- **Radio Options**: CC1101, NRF24, or LoRa (SPI bus)
- **I/O**: IR transmit/receive, RF transmit/receive (IR-based and 433/868MHz RF supported)
- **Buttons**: Select=GPIO4, left=GPIO5, right=GPIO6, back=GPIO7, up=GPIO40, down=GPIO41 (active-low, internal pull-ups)
- **Status LED**: Not configured; GPIO40 is assigned to the Up button
- **USB**: Native USB support (CDC + custom HID)
- **Communication**: Separate SPI buses for display, SD card, and radio modules

## Display Pinout (ST7789)

| Display Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| CS | 15 | Chip Select |
| RESET | 16 | Reset (active-LOW) |
| DC | 17 | Data/Command |
| MOSI | 18 | Serial Data In |
| MISO | 38 | Serial Data Out |
| SCK | 21 | Clock |
| BL/LED | 39 | Backlight (PWM) |

Touch is currently disabled. The radio bus uses GPIO12/13/11 for SCK/MISO/MOSI.

## SD Card (SPI)

The SD card shares the radio SPI signals (SCK=12, MISO=13, MOSI=11) and uses CS=46.

## Radio Modules (CC1101/NRF24) - SPI Bus Pins

The radio modules share a separate SPI bus (SCK=12, MISO=13, MOSI=11):

### CC1101 (FSK radio module)
| CC1101 Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| MOSI | 11 | Serial Data In |
| MISO | 13 | Serial Data Out |
| SCK | 12 | Clock |
| CS | 10 | Chip Select |
| GDO0 | 9 | Data Output |

### NRF24 (2.4GHz wireless module)
| NRF24 Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power (needs 3A supply!) |
| GND | GND | Ground |
| MOSI | 11 | Serial Data In |
| MISO | 13 | Serial Data Out |
| SCK | 12 | Clock |
| CS | 14 | Chip Select |
| CE | 8 | Chip Enable |

**Note**: The SPI signal pins are shared; CC1101 and NRF24 have separate CS and control pins.

## IR & RF Pins (Single-Pin Modules)

For IR LED and single-pin RF receivers/transmitters:

| Function | GPIO Options |
|---|---|
| IR TX | GPIO1 |
| IR RX | GPIO2 |
| RF TX (433/868MHz) | GPIO3, GPIO1, GPIO2 |
| RF RX (433/868MHz) | GPIO46, GPIO1, GPIO2 |

## User Input & LED

| Input/Output | ESP32-S3 Pin | Type |
|---|---|---|
| Select / OK Button | 4 | Tactile switch, active-low |
| Left Button | 5 | Tactile switch, active-low |
| Right Button | 6 | Tactile switch, active-low |
| Back Button | 7 | Tactile switch, active-low |
| Up Button | 40 | Tactile switch, active-low |
| Down Button | 41 | Tactile switch, active-low |

## I2C Interface (Grove/Standard Sensors)

| Pin Name | ESP32-S3 Pin | Purpose |
|---|---|---|
| SDA | 8 | I2C Data (shared with NRF24 CE and UART1 TX) |
| SCL | 46 | I2C Clock (shared with UART1 RX and RF RX) |

**Note**: Do not use the NRF24 and Grove I2C simultaneously; both use GPIO8.

## Serial Interfaces

| Interface | TX Pin | RX Pin | Purpose |
|---|---|---|
| UART0 (USB CDC) | — | — | Native USB serial (programming & debug) |
| UART1 (GPS/Ext) | 8 | 46 | External serial (shared with Grove I2C pins) |

USB is native on the ESP32-S3 via GPIO19/GPIO20 (internal).

## Power Supply

- **Logic voltage**: 3.3V
- **Supply current**: ~400mA typical (display + touch + MCU)
- **Peak current**:
  - ~800mA with radio + backlight
  - **~2500mA with NRF24** (provide dedicated 3A supply if using NRF24!)

Use a high-quality USB power supply (2A minimum, 3A recommended if using NRF24).

## SPI Architecture

The ST7789 uses MOSI=18, MISO=38, SCK=21, and CS=15. CC1101 and NRF24 use the separate shared radio bus MOSI=11, MISO=13, SCK=12. CC1101 uses CS=10/GDO0=9; NRF24 uses CS=14/CE=8.

## Wiring Notes

1. **Separate SPI buses**: The display and radio modules use distinct SPI signal pins.
2. **NRF24 Power**: The NRF24 module requires a dedicated 3A power supply. Do **NOT** power it from the USB port alone—use a separate 3.3V regulator.
3. **Backlight**: GPIO39 supports PWM for brightness control (0-255).
4. **Reset**: Display RESET (GPIO16) is active LOW. Normally tied HIGH through resistor or managed by firmware.
5. **Buttons**: The configured input buttons use GPIO4 through GPIO7.
6. **USB Serial**: Unlike older ESP32, this board has native USB. Use USB for uploads and debugging (no FTDI chip needed).
7. **Color Order**: ST7789 configured for RGB→BGR conversion.
8. **SPI Frequencies**: 60MHz display write, 20MHz display read.

## Features

- **Dual-core 240MHz processor** — More performance-intensive tasks
- **USB Native Support** — Faster uploads, serial over USB
- **More GPIO** — Supports more peripheral devices simultaneously
- **Flash and PSRAM** — 16MB flash with 8MB OPI PSRAM
- **IR** — GPIO1 transmit and GPIO2 receive
- **Advanced Radio Options** — CC1101, NRF24, and optional W5500 Ethernet
