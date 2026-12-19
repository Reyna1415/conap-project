# Habitat control case

*(Lee esto en [Español](README-es.md))*

A portable case that controls the temperature and humidity of the enclosure of a
rescued animal and records it on camera. The case lets staff keep a terrarium at the
right conditions without constant manual intervention, and watch the animal
remotely from a phone.

## Block diagram

![Habitat control case](docs/climate-monitor-block-diagram.drawio.svg)

## How it works

- **Climate control.** The operator sets the target temperature (15 to 40 °C) and
  the humidifier intensity (levels 1 to 10) with two knobs. A DHT22 sensor
  measures temperature and humidity, and a PID control keeps the temperature at
  the target using a resistive heater and a fan.
- **Humidity.** An ultrasonic humidifier adds water vapor when needed. It only
  works with the water tank above the minimum level.
- **Air quality.** An MQ-135 sensor measures the air quality of the environment.
- **Local display.** An LCD shows the current environment, temperature and
  humidity, and the selected values.
- **Video surveillance.** Two cameras connected to a DVR record the animal, and
  the video can be watched live and played back from a mobile app.

## Controls
 
| Control | Function |
|---|---|
| ON/OFF switch | Powers the unit|
| Switch: climate control | Turns the temperature control on |
| Switch: monitoring | Turns on the recording of both cameras |
| Switch: humidifier | Turns the humidity control on |
| Switch: heater power | Changes the heater's power |
| Red knob | Target temperature, 15 to 40 °C |
| Blue knob | Humidifier intensity, 1 to 10 |
| LCD | Shows the welcome messages, then environment, temperature and humidity |
| Water nozzle and level window | Filling the humidifier tank |
| Handle | Carrying the case |
 
## Components
 
| Function | Component |
|---|---|
| Microcontroller | Arduino Pro Mini (ATmega328P) |
| Temperature and humidity | DHT22 (AM2302) |
| Air quality | MQ-135 |
| Display | LCD |
| Inputs | 2 potentiometers and switches |
| Heating | Resistive heater with fan, taken from a repurposed appliance |
| Humidifier | Ultrasonic humidifier bought locally and modified, switched with a pulse from the board |
| Power switching | MOC3021 optocouplers with TRIACs (BTB10-800BW and TPDV840) and a 2N7002 MOSFET |
| Video | DVR and cameras |
| Enclosure | Metal case from a computer, painted |
 
## Schematics
 
The schematic and PCB drawings are in the technical manual
([`docs/MANUAL_TECNICO_MALETIN.pdf`](docs/MANUAL_TECNICO_MALETIN.pdf), figures 11
to 14). Notes on the board:
 
- Two AC channels use a MOC3021 optocoupler driving a TRIAC: U1 with a
  BTB10-800BW (output J4) and U2 with a TPDV840.
- The humidifier is switched with a 2N7002 MOSFET.
- Connectors for the DHT22, the MQ-135, the LCD, two potentiometers, the DC
  input and several 2-pin connectors (J1 to J4).
- 10 kΩ resistors on the inputs and on the optocoupler stages.
    
## Documentation
 
- [User manual](docs/MANUAL_DE_USUARIO_MALETIN.pdf) (Spanish)
- [Technical manual](docs/MANUAL_TECNICO_MALETIN.pdf) (Spanish)
 
## Structure of this module
 
```
climate-monitor/
├── README.md
├── README-es.md
├── hardware/
│   └── climatizador.pdsprj
└── docs/
    ├── MANUAL_DE_USUARIO_MALETIN.pdf
    ├── MANUAL_TECNICO_MALETIN.pdf
    ├── climate-monitor-block-diagram.drawio.png
    └── climate-monitor-block-diagram.drawio.svg
```