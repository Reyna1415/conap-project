# Sonda de temperatura y humedad

*(Read this in [English](README.md))*

Sistema inalámbrico para monitorear la temperatura y la humedad de nidos de tortugas en tortugarios. Tres sondas con sensores se entierran en los nidos y transmiten por radio (433 MHz) a un mando portátil que muestra los valores en una pantalla LCD y los guarda en una microSD con fecha y hora.

## Diagrama de bloques

![Sonda y mando](docs/probe-block-diagram.drawio.svg)

## Cómo funciona

Cada estaca mide temperatura (DS18B20) y humedad de la arena (sensor capacitivo) y transmite un paquete de 22 bits a intervalos aleatorios. El mando recibe los paquetes, muestra el canal elegido (1 a 3) y, al presionar el botón de guardar, escribe una línea en la microSD. Los archivos se importan después a una hoja de Excel para consultarlos y filtrarlos.

## Estructura del módulo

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
 
### Sonda
 
| Función | Componente |
|---|---|
| Microcontrolador | ATtiny85 |
| Temperatura | Sonda DS18B20 con resistencia pull-up de 4.7 kΩ |
| Humedad | Sensor capacitivo de humedad de suelo |
| Radio | Transmisor RF 433 MHz |
| Alimentación | Batería Li-ion 3.7 V 2800 mAh + módulo BMS/cargador 1S (micro USB) + interruptor |
 
**Pinout del ATtiny85**
 
| Pin | Puerto | Señal |
|---|---|---|
| 3 | PB4 | DATA del DS18B20 (con 4.7 kΩ a V+) |
| 5 | PB0 | DATA del transmisor 433 MHz |
| 7 | PB2 (ADC1 / A1) | Salida analógica (AOUT) del sensor de humedad |
| 4 | GND | GND |
| 8 | VCC | V+ (batería, tras el interruptor) |
| 1, 2, 6 | PB5, PB3, PB1 | Sin conexión |
 
### Mando
 
| Función | Componente |
|---|---|
| Microcontrolador | Mega Pro (ATmega2560) |
| Radio | Receptor RF 433 MHz |
| Pantalla | LCD 16x2 con interfaz I2C (dirección 0x27) |
| Almacenamiento | Módulo microSD (SPI) |
| Fecha y hora | RTC DS3231 (I2C) |
| Entradas | 2 pulsadores: canal y guardar |
| Alimentación | Batería Li-ion 3.7 V 2800 mAh + BMS 1S + convertidor DC boost a 5 V + interruptor |
 
**Pinout del Mega Pro**
 
| Señal | Pin | Notas |
|---|---|---|
| DATA del receptor 433 MHz | 19 | Interrupción 4 (`enableReceive(4)`) |
| Pulsador CANAL | 7 | Activo en bajo |
| Pulsador GUARDAR | 6 | Activo en bajo |
| microSD CS | 24 | |
| microSD MOSI / MISO / SCK | 51 / 50 / 52 | SPI por hardware |
| LCD I2C y RTC: SDA / SCL | 20 / 21 | Bus I2C compartido |
 
## Protocolo de radio
 
Las estacas usan la librería RCSwitch (protocolo 0, pulso de 200 µs, 6
repeticiones). Cada paquete es un número de 22 bits:
 
| Bits | Contenido |
|---|---|
| 0 a 9 | Temperatura cruda del DS18B20 (dividir entre 16 para obtener °C) |
| 10 a 19 | Humedad cruda del ADC (0 a 1023) |
| 20 a 21 | Número de estaca (1, 2 o 3) |
 
El mando convierte la humedad cruda a porcentaje con una calibración propia de
cada estaca (`map(crudo, húmedo, seco, 100, 0)`, limitado a 0-100 %):
 
| Estaca | Valor crudo con 100 % | Valor crudo con 0 % |
|---|---|---|
| 1 | 338 | 689 |
| 2 | 318 | 612 |
| 3 | 310 | 457 |

## Firmware
 
**Librerías**
 
- Estaca: `OneWire`, `RCSwitch`, `tinysnore`
- Mando: `RCSwitch`, `LiquidCrystal_I2C`, `RTClib`, `SD`, `SPI`, `Wire`

## Formato de los datos
 
El mando agrega una línea por cada guardado en el archivo `CONAP.txt` de la
microSD, separada por comas:
 
```
canal,temperatura,humedad,fecha,hora
1,19.44°C,25%,15/10/2022,22:48:25
```

 