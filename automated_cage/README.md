# Automated Cage

*(Lee esto en [Español](README-es.md))*

A remote-controlled cage that traps and releases animals, with live video surveillance. The operator watches the inside of the cage on the handheld controller's screen and decides when to capture or release the animal.

## Block diagram

![Cage and controller](docs/cage-block-diagram.drawio.svg)

## How it works

- **Surveillance.** A camera in the cage sends live video to a monitor on the
  controller over a dedicated wireless video link.
- **Capture.** Ultrasonic sensors detect the animal inside, so the capture wall
  can be activated when most of its body is in the cage, avoiding injury. The
  operator can also trigger the capture from the controller.
- **Release.** From the controller, the solenoid latches are opened and the
  three sides of the cage that serve as release doors are freed.
- **Commands.** The controller and the cage exchange commands over a radio link,
  each side with its own microcontroller.

## Controller
 
| Control | Function |
|---|---|
| ON/OFF switch (side) | Switches the controller on and off |
| Capture button | Activates the capture door when the animal is inside |
| Surveillance button | Turns on the cage's video transmission |
| Release button | Releases the animal by opening the three sides |
| Display controls | Screen settings |
| Battery indicator | Shows the controller's battery level |
| Antennas | One for data transmission, one for video reception |
| DC jack | Battery charging with the supplied charger |
 
## Cage
 
| Part | Function |
|---|---|
| ON/OFF switch | Switches the cage electronics on and off |
| Control box | Holds the whole circuit |
| Green button and indicator | Turns on the battery level indicator |
| Red button | Pressed for 1 second, turns on the video transmission; pressed for 3 seconds, activates the release function |
| Antenna | Receives the release and surveillance commands |
| Solenoid bolt (*cerrojo*) | Locks and unlocks the doors electrically |
| Latch (*cerradero*) | Holds the doors and the release door |
| Safety pin (*pasador*) | Mechanical safety lock |
| Handles | Make the cage easy to carry |
 
## Components
 
Taken from the technical manual.
 
| Function | Component |
|---|---|
| Microcontroller (controller and cage) | Arduino Pro Mini (ATmega328P) |
| Command radio (both sides) | RX/TX module with external antenna |
| Video | Wireless video transmitter/receiver pair (A8) and camera |
| Display | Monitor with AV input |
| Detection | Waterproof ultrasonic sensor |
| Locks | Solenoids |
| Cage drivers | 5 x IRFZ44N MOSFETs |
| Regulation | 7805 voltage regulators (two in the controller, one in the cage) |
| Inputs | Push buttons |
| Power | Li-ion batteries 3.7 V 2800 mAh and 4S BMS module |
 
## Schematics
 
The schematics and PCB drawings are in the technical manual
([`docs/MANUAL TÉCNICO JAULA.pdf`](docs/MANUAL TÉCNICO JAULA.pdf), figures 11 to
16). Notes on the cage board:
 
- Five IRFZ44N channels switch the loads: three with a 1 kΩ gate resistor and a
  50 kΩ pull-down (connectors J1, J2 and J3) and two with a 10 kΩ gate resistor
  (connectors J6 and J9).
- Two 4-pin connectors (J7 and J8) and a 7-pin connector (J4) join the board
  with the sensors and the radio.
- A status LED with a 10 kΩ resistor.

## Operation and safety
 
- Place the cage on ground with a slope of 45° or less.
- Switch the cage on only when it is in position to capture or release.
- Check the batteries of the controller and the cage before going out to the field.
- If anything fails, fit the safety pins and switch the device off.
- Clean with a damp cloth, compressed air and a brush.
- Do not force the opening of the solenoids and do not put objects on the cage.
- For exclusive use by trained operators.
 
## Documentation
 
- [User manual](docs/MANUAL%20DE%20USUARIO%20JAULA.pdf) (Spanish)
- [Technical manual](docs/MANUAL%20T%C3%89CNICO%20JAULA.pdf) (Spanish)

## Structure of this module
 
```
automated_cage/
├── README.md
├── README-es.md
├── hardware/
│   ├── control_jaula.pdsprj
│   └── jaula pbc.pdsprj
└── docs/
    ├── MANUAL DE USUARIO JAULA.pdf
    ├── MANUAL TÉCNICO JAULA.pdf
    ├── cage-block-diagram.drawio.png
    └── cage-block-diagram.drawio.svg
```
