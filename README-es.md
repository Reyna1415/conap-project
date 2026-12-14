# Proyecto CONAP: Equipos de Instrumentación y Monitoreo

*(Read this in [English](README.md))*

Equipos electrónicos de instrumentación y monitoreo diseñados y construidos a medida. Este repositorio agrupa tres módulos independientes desarrollados para la sede de CONAP en Quetzaltenango.

## Módulos

| Módulo | Descripción | Contenido |
|---|---|---|
| [Sonda de temperatura y humedad](./temp_hum_probe/) | Estacas inalámbricas que miden temperatura y humedad de suelos, con mando portátil que muestra y registra datos. | Firmware, Hardware, Docs |
| [Jaula Automatizada](./automated_cage/) | Jaula atrapadora y liberadora, automática y de control remoto con videovigilancia en vivo. | Hardware, Docs |
| [Monitor de clima](./climate-monitor/) | Sistema portátil que controla la temperatura y humedad del entorno con monitoreo de video. | Hardware, Docs |

## Estructura del repositorio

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

Cada módulo tiene su propio README con el detalle de su hardware, su
funcionamiento y su documentación.

## Contexto

Los tres módulos se desarrollaron como proyecto de graduación en la Universidad
Mesoamericana de Quetzaltenango (Facultad de Ingeniería), en febrero de 2023.

## Diseño común

- La sonda de temperatura/humedad y la jaula automatizada' tienen cada uno una unidad de campo y un mando
  portátil que se comunican por radio, alimentados con celdas Li-ion recargables
  (3.7 V, 2800 mAh) y un módulo de protección BMS.
- El monitor de climas se alimenta de la red eléctrica.
- Microcontroladores AVR programados en el entorno Arduino: ATtiny85, Pro Mini (ATmega328P) y Mega Pro (ATmega2560).
- Cada módulo incluye manual de usuario y manual técnico, escritos en español.