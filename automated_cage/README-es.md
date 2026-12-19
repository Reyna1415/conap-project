# Jaula automática

*(Read this in [English](README.md))*

Jaula de control remoto que atrapa y libera animales, con videovigilancia en
vivo. El operador observa el interior de la jaula en la pantalla del mando
portátil y decide cuándo capturar o liberar al ejemplar.

## Diagrama de bloques

![Jaula y mando](docs/cage-block-diagram.drawio.svg)

## Cómo funciona

- **Vigilancia.** Una cámara en la jaula envía video en vivo a un monitor del
  mando por un enlace de video inalámbrico independiente.
- **Captura.** Sensores ultrasónicos detectan al ejemplar dentro, de modo que la
  pared de captura se pueda activar cuando la mayor parte de su cuerpo está en la
  jaula, evitando daños. El operador también puede accionar la captura desde el
  mando.
- **Liberación.** Desde el mando se abren los cerrojos de solenoide y se liberan
  los tres lados de la jaula que funcionan como puertas de liberación.
- **Órdenes.** El mando y la jaula intercambian órdenes por un enlace de radio,
  cada lado con su propio microcontrolador.

## Mando
 
| Control | Función |
|---|---|
| Interruptor ON/OFF (lateral) | Enciende y apaga el mando |
| Botón de captura | Activa la puerta de captura cuando el ejemplar está dentro |
| Botón de vigilancia | Activa la transmisión de video de la jaula |
| Botón de liberación | Libera al ejemplar abriendo los tres lados |
| Controles de pantalla | Configuración de la pantalla |
| Indicador de batería | Muestra la carga de la batería del mando |
| Antenas | Una para transmisión de datos y otra para recepción de video |
| Entrada de carga | Carga de la batería con el cargador suministrado |
 
## Jaula
 
| Parte | Función |
|---|---|
| Interruptor ON/OFF | Enciende y apaga la electrónica de la jaula |
| Caja de mando | Contiene todo el circuito |
| Botón e indicador verde | Enciende el indicador de carga de la batería |
| Botón rojo | Con 1 segundo de presión enciende la transmisión de video; con 3 segundos activa la función de liberar |
| Antena | Recibe las órdenes de liberación y vigilancia |
| Cerrojo (solenoide) | Asegura y libera las puertas de forma eléctrica |
| Cerradero | Sujeta las puertas y la puerta de liberación |
| Pasador | Seguro mecánico adicional |
| Agarraderas | Facilitan el transporte |
 
## Componentes
 
Tomados del manual técnico.
 
| Función | Componente |
|---|---|
| Microcontrolador (mando y jaula) | Arduino Pro Mini (ATmega328P) |
| Radio de órdenes (ambos lados) | Módulo RX/TX con antena externa |
| Video | Par transmisor/receptor de video inalámbrico (A8) y cámara |
| Pantalla | Monitor con entrada AV |
| Detección | Sensor ultrasónico a prueba de agua |
| Cierres | Solenoides |
| Control en la jaula | 5 MOSFET IRFZ44N |
| Regulación | Reguladores de voltaje 7805 (dos en el mando, uno en la jaula) |
| Entradas | Pulsadores |
| Alimentación | Baterías Li-ion 3.7 V 2800 mAh y módulo BMS 4S |
 
## Esquemáticos
 
Los esquemáticos y los diseños de PCB están en el manual técnico
([Manual técnico](docs/MANUAL%20T%C3%89CNICO%20JAULA.pdf), imágenes 11 al 16) Notas sobre la placa de la jaula:
 
- Cinco canales con IRFZ44N conmutan las cargas: tres con resistencia de
  compuerta de 1 kΩ y pull-down de 50 kΩ (conectores J1, J2 y J3) y dos con
  resistencia de compuerta de 10 kΩ (conectores J6 y J9).
- Dos conectores de 4 pines (J7 y J8) y uno de 7 pines (J4) unen la placa con
  los sensores y la radio.
- Un LED de estado con resistencia de 10 kΩ.
 
## Operación y seguridad
 
- Coloca la jaula en un terreno con una pendiente de 45° o menos.
- Enciende la jaula solo cuando esté en posición de capturar o liberar.
- Revisa las baterías del mando y de la jaula antes de salir a campo.
- Ante cualquier falla, coloca los pasadores de seguridad y apaga el dispositivo.
- Limpia con un paño húmedo, aire comprimido y una brocha.
- No fuerces la apertura de los solenoides ni coloques objetos sobre la jaula.
- Uso exclusivo para operadores capacitados.
 
## Documentación
 
- [Manual de usuario](docs/MANUAL%20DE%20USUARIO%20JAULA.pdf)
- [Manual técnico](docs/MANUAL%20T%C3%89CNICO%20JAULA.pdf)
 
## Estructura del módulo
 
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
