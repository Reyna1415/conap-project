# Temperature and Humidity Probe

*(Lee esto en [Español](README-es.md))*

A wireless system for monitoring the temperature and humidity of sea turtle nests at turtle hatcheries. Three probes with sensors are buried in the nests and transmit over 433 MHz radio to a handheld controller, which shows the values on an LCD and saves them to a microSD card with a date and time stamp.

## Block diagram

![Probe and controller](docs/probe-block-diagram.drawio.svg)

## How it works

Each stake measures temperature (DS18B20) and sand moisture (capacitive sensor) and transmits a 22-bit packet at random intervals. The controller receives the packets, shows the selected channel (1 to 3) and, when the save button is pressed, writes a line to the microSD card. The files are later imported into an Excel sheet for review and filtering.

## Module structure

```text
├── README.md
├── README-es.md
├── firmware/
│   ├── TX_ESTACAS/TX_ESTACAS.ino
│   └── TERMOMETRO_v0_6/TERMOMETRO_v0_6.ino
├── hardware/
│   ├── Mando termómetro.pdsprj
│   └── Termómetro SMD.pdsprj
└── docs/
    ├── MANUAL DE USUARIO SONDA.pdf
    ├── MANUAL TÉCNICO SONDA.pdf
    ├── probe-block-diagram.drawio.png
    └── probe-block-diagram.drawio.svg
```

## Hardware

### Probe

| Function | Component |
|---|---|
| Microcontroller | ATtiny85 |
| Temperature | DS18B20 probe with a 4.7 kΩ pull-up resistor |
| Moisture | Capacitive soil moisture sensor |
| Radio | 433 MHz RF transmitter |
| Power | 3.7 V 2800 mAh Li-ion battery + 1S BMS/charger module (micro USB) + switch |

**ATtiny85 pinout**

| Pin | Port | Signal |
|---|---|---|
| 3 | PB4 | DS18B20 DATA (with 4.7 kΩ to V+) |
| 5 | PB0 | 433 MHz transmitter DATA |
| 7 | PB2 (ADC1 / A1) | Moisture sensor analog output (AOUT) |
| 4 | GND | GND |
| 8 | VCC | V+ (battery, after the switch) |
| 1, 2, 6 | PB5, PB3, PB1 | Not connected |

### Controller

| Function | Component |
|---|---|
| Microcontroller | Mega Pro (ATmega2560) |
| Radio | 433 MHz RF receiver |
| Display | 16x2 LCD with I2C interface (address 0x27) |
| Storage | microSD module (SPI) |
| Date and time | DS3231 RTC (I2C) |
| Inputs | 2 push buttons: channel and save |
| Power | 3.7 V 2800 mAh Li-ion battery + 1S BMS + DC boost converter to 5 V + switch |

**Mega Pro pinout**

| Signal | Pin | Notes |
|---|---|---|
| 433 MHz receiver DATA | 19 | Interrupt 4 (`enableReceive(4)`) |
| CHANNEL button | 7 | Active low |
| SAVE button | 6 | Active low |
| microSD CS | 24 | |
| microSD MOSI / MISO / SCK | 51 / 50 / 52 | Hardware SPI |
| I2C LCD and RTC: SDA / SCL | 20 / 21 | Shared I2C bus |

## Radio protocol

The stakes use the RCSwitch library (protocol 0, 200 µs pulse length, 6
repetitions). Each packet is a 22-bit number:

| Bits | Content |
|---|---|
| 0 to 9 | Raw DS18B20 temperature (divide by 16 to get °C) |
| 10 to 19 | Raw ADC moisture reading (0 to 1023) |
| 20 to 21 | Stake number (1, 2 or 3) |

The controller converts the raw moisture value to a percentage using a
calibration specific to each stake (`map(raw, wet, dry, 100, 0)`, clamped to
0-100 %):

| Stake | Raw value at 100 % | Raw value at 0 % |
|---|---|---|
| 1 | 338 | 689 |
| 2 | 318 | 612 |
| 3 | 310 | 457 |

## Firmware

**Libraries**

- Stake: `OneWire`, `RCSwitch`, `tinysnore`
- Controller: `RCSwitch`, `LiquidCrystal_I2C`, `RTClib`, `SD`, `SPI`, `Wire`

## Data format

The controller appends one line per save to the `CONAP.txt` file on the microSD
card, comma-separated:

```
channel,temperature,humidity,date,time
1,19.44°C,25%,15/10/2022,22:48:25
```