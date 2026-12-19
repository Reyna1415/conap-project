# Maletín climatizador (sistema de control de hábitat de vida silvestre)

*(Read this in [English](README.md))*

Maletín portátil que controla la temperatura y la humedad del recinto de un
animal rescatado y lo graba en video. El maletín permite
mantener un terrario en las condiciones adecuadas sin intervención manual
constante, y vigilar al animal a distancia desde un teléfono.

## Diagrama de bloques

![Maletín climatizador](docs/probe-block-diagram.drawio.svg)

## Cómo funciona

- **Control del clima.** El operador fija la temperatura deseada (15 a 40 °C) y la
  intensidad del humidificador (niveles del 1 al 10) con dos perillas. Un sensor
  DHT22 mide la temperatura y la humedad, y un control PID mantiene la
  temperatura en el valor deseado con una resistencia calefactora y un ventilador.
- **Humedad.** Un humidificador ultrasónico agrega vapor de agua cuando hace
  falta. Solo funciona con el tanque de agua por encima del nivel mínimo.
- **Calidad del aire.** Un sensor MQ-135 mide la calidad del aire del ambiente.
- **Visualización local.** Una pantalla LCD muestra el estado actual del ambiente,
  la temperatura y la humedad, y los valores seleccionados.
- **Videovigilancia.** Dos cámaras conectadas a un DVR graban al animal, y el video
  se puede ver en vivo y reproducir desde una aplicación móvil.
	 
## Controles
 
| Control | Función |
|---|---|
| Interruptor ON/OFF | Enciende la unidad (una luz roja indica que está encendida) |
| Switch de climatización | Activa el control de temperatura |
| Switch de monitoreo | Activa la grabación de ambas cámaras |
| Switch de humidificador | Activa el control de humedad |
| Switch de potencia del calefactor | Modifica la potencia del calefactor |
| Perilla roja | Temperatura deseada, de 15 a 40 °C |
| Perilla azul | Intensidad del humidificador, de 1 a 10 |
| Pantalla LCD | Muestra los mensajes de bienvenida y luego ambiente, temperatura y humedad |
| Boquilla y visor de nivel | Llenado del tanque del humidificador |
| Agarradera | Transporte del maletín |

## Componentes
  
| Función | Componente |
|---|---|
| Microcontrolador | Arduino Pro Mini (ATmega328P) |
| Temperatura y humedad | DHT22 (AM2302) |
| Calidad del aire | MQ-135 |
| Pantalla | LCD |
| Entradas | 2 potenciómetros e interruptores |
| Calefacción | Resistencia calefactora con ventilador, tomada de un electrodoméstico reutilizado |
| Humidificador | Humidificador ultrasónico comprado localmente y modificado, activado con un pulso desde la placa |
| Conmutación de potencia | Optoacopladores MOC3021 con TRIAC (BTB10-800BW y TPDV840) y un MOSFET 2N7002 |
| Video | DVR y cámaras |
| Carcasa | Gabinete metálico de computadora, pintado |

## Esquemáticos
 
El esquemático y los diseños de PCB están en el manual técnico
([`docs/MANUAL_TECNICO_MALETIN.pdf`](docs/MANUAL_TECNICO_MALETIN.pdf), imágenes 11
a 14). Notas sobre la placa:
 
- Dos canales de corriente alterna usan un optoacoplador MOC3021 que maneja un
  TRIAC: U1 con un BTB10-800BW (salida J4) y U2 con un TPDV840.
- El humidificador se conmuta con un MOSFET 2N7002.
- Conectores para el DHT22, el MQ-135, la LCD, dos potenciómetros, la entrada de
  corriente continua y varios conectores de 2 pines (J1 a J4).
- Resistencias de 10 kΩ en las entradas y en las etapas de los optoacopladores.

## Documentación
 
- [Manual de usuario](docs/MANUAL_DE_USUARIO_MALETIN.pdf)
- [Manual técnico](docs/MANUAL_TECNICO_MALETIN.pdf)
 
## Estructura del módulo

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

