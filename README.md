# CONAP Project: Instrumentation and Monitoring Equipment

*(Leer en [Español](README-es.md))*

Custom-designed and built electronic instrumentation and monitoring equipment. This repository groups three independent modules developed for the CONAP facility in Quetzaltenango.

## Modules

| Module | Description | Contents |
|---|---|---|
| [Temperature and Humidity Probe](./temp_hum_probe/) | Wireless stakes that measure soil temperature and humidity, with a portable controller that displays and logs data. | Firmware, Hardware, Docs |
| [Automated Cage](./automated_cage/) | Automatic trapping and releasing cage with remote control and live video surveillance. | Hardware, Docs |
| [Climate Monitor](./climate-monitor/) | Portable system that controls the environment's temperature and humidity with video monitoring. | Hardware, Docs |

## Repository Structure

```text
conap-project/
├── README.md
├── README-es.md
├── temp_hum_probe/
│   ├── firmware/
│   ├── hardware/
│   └── docs/
├── automated_cage/
│   ├── hardware/
│   └── docs/
└── climate-monitor/
    ├── hardware/
    └── docs/
```

Each module has its own README.md with details about its hardware, operation, and technical documentation.

## Context

The three modules were developed as a graduation project at Universidad Mesoamericana de Quetzaltenango (Faculty of Engineering), in February 2023.

## Common Design

- Power: The temperature/humidity probe and the automated cage each feature a field unit and a portable controller that communicate via radio. They are powered by rechargeable Li-ion cells (3.7 V, 2800 mAh) with a BMS protection module. The climate monitor is powered directly from the electrical grid.

- Microcontrollers: AVR microcontrollers programmed in the Arduino environment were used: ATtiny85, Pro Mini (ATmega328P), and Mega Pro (ATmega2560).

- Documentation: Each module includes a user manual and a technical manual, originally written in Spanish.