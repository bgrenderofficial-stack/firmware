# ESP32-S3 with ST7789 Display Wiring Guide

This is the most advanced board, featuring the ESP32-S3 microcontroller with dual-core processing, native USB support, and multiple wireless capabilities.

## Components

- **MCU**: ESP32-S3 (dual-core, USB native support)
- **Display**: ST7789 SPI TFT LCD with RGB-BGR color order (240x240)
- **Touchscreen**: XPT2046 support is disabled in this board profile
- **Radio Options**: CC1101 and NRF24 (separate, dynamically selected SPI pin routes)
- **I/O**: IR transmit/receive, RF transmit/receive (IR-based and 433/868MHz RF supported)
- **Buttons**: Select=GPIO4, left=GPIO5, right=GPIO6 (active-low, internal pull-ups); hold Select for 2 seconds to go back
- **Status LED**: WS2812B on GPIO48
- **USB**: Native USB support (CDC + custom HID)
- **Communication**: Separate SPI pin mappings for display, SD card, and radio modules

## Display Pinout (ST7789)

| Display Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| CS | 15 | Chip Select |
| RESET | 16 | Reset (active-LOW) |
| DC | 17 | Data/Command |
| MOSI | 18 | Serial Data In |
| SCK | 21 | Clock |
| BL/LED | 39 | Backlight (PWM) |

Touch is currently disabled. The TFT keeps its own SPI bus; SD, CC1101, and NRF24L01 use distinct pin sets.

## SD Card (SPI)

The SD card uses SCK=12, MISO=13, MOSI=11, and CS=46.

## Radio Modules - SPI Pinouts

### CC1101 (FSK radio module)
| CC1101 Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| MOSI | 38 | Serial Data In |
| MISO | 47 | Serial Data Out |
| SCK | 19 | Clock |
| CS | 10 | Chip Select |
| GDO0 | 9 | Data Output |

### NRF24 (2.4GHz wireless module)
| NRF24 Pin | ESP32-S3 Pin | Purpose |
|---|---|---|
| VCC | 3.3V | Power (needs 3A supply!) |
| GND | GND | Ground |
| MOSI | 41 | Serial Data In |
| MISO | 40 | Serial Data Out |
| SCK | 42 | Clock |
| CS | 14 | Chip Select |
| CE | 7 | Chip Enable |

**Note**: These modules have separate SPI signal pins and CS lines.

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
| Status LED | 48 | WS2812B |

## I2C Interface (Grove/Standard Sensors)

| Pin Name | ESP32-S3 Pin | Purpose |
|---|---|---|
| SDA | 8 | I2C Data |
| SCL | 46 | I2C Clock (shared with UART1 RX and RF RX) |

**Note**: NRF24 CE is on GPIO7, separate from Grove I2C.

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

The ST7789 remains on its own bus (MOSI=18, SCK=21, CS=15). The firmware selects the SD (SCK=12/MISO=13/MOSI=11), CC1101 (SCK=19/MISO=47/MOSI=38), and NRF24L01 (SCK=42/MISO=40/MOSI=41) SPI pin routes before use and holds the other modules' CS lines HIGH to prevent MISO contention.

## Wiring Notes

1. **Separate SPI pin mappings**: The display and radio modules use distinct SPI signal pins.
2. **NRF24 Power**: The NRF24 module requires a dedicated 3A power supply. Do **NOT** power it from the USB port alone—use a separate 3.3V regulator.
3. **Backlight**: GPIO39 supports PWM for brightness control (0-255).
4. **Reset**: Display RESET (GPIO16) is active LOW. Normally tied HIGH through resistor or managed by firmware.
5. **Buttons**: The configured input buttons use GPIO4 through GPIO6.
6. **USB Serial**: Unlike older ESP32, this board has native USB. Use USB for uploads and debugging (no FTDI chip needed).
7. **Color Order**: ST7789 configured for RGB→BGR conversion.
8. **SPI Frequencies**: 80MHz display write; readback is disabled on this write-only panel.

## Features

- **Dual-core 240MHz processor** — More performance-intensive tasks
- **USB Native Support** — Faster uploads, serial over USB
- **More GPIO** — Supports more peripheral devices simultaneously
- **Flash and PSRAM** — 16MB flash with 8MB OPI PSRAM
- **IR** — GPIO1 transmit and GPIO2 receive
- **Advanced Radio Options** — CC1101, NRF24, and optional W5500 Ethernet
