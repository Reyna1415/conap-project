// ***************TX ESTACAS*****************
//*************CONEXIÓN ATTINY 85************
/*PIN 1 -> N/C                  RST
  PIN 2 -> N/C 
  PIN 3 -> DATA DS18B20 (PB4)
  PIN 4 -> GND
  PIN 5 -> DATA 433Mhz  (PB0)   MOSI
  PIN 6 -> N/C                  MISO
  PIN 7 -> DATA HW-390  (A1)    SCK
  PIN 8 -> VCC
*/
// *****************DS18B20******************
#include <OneWire.h>
#define _INIT_CONV 0x44
#define _LEC_DS18B20 0xBE
OneWire  DS18B20(4);
long TEMPERATURA;
byte DIRECCION_DS18B20[8];

void LECTURA_DS18B20() {
  DS18B20.search(DIRECCION_DS18B20);
  DS18B20.reset();
  DS18B20.select(DIRECCION_DS18B20);
  DS18B20.write(_INIT_CONV, 1);
  delayMicroseconds(120);
  DS18B20.reset();
  DS18B20.select(DIRECCION_DS18B20);
  DS18B20.write(_LEC_DS18B20);
  TEMPERATURA = DS18B20.read();
  TEMPERATURA = (DS18B20.read() << 8) + TEMPERATURA;
  return TEMPERATURA;
}

//******************HW-390*******************
long HUMEDAD;

//*****************RF433Mhz******************
#include <tinysnore.h>
#include <RCSwitch.h>
RCSwitch RF433Mhz = RCSwitch();
int transmission_interval = 180;

//long NODO = 1; // ESTACA 1
//long NODO = 2; // ESTACA 2
long NODO = 3; // ESTACA 3

//*******************************************
void setup() {
  pinMode(A1, INPUT);
  pinMode(0, OUTPUT);
  RF433Mhz.setProtocol(0);
  RF433Mhz.setRepeatTransmit(6);
  RF433Mhz.setPulseLength(200);
  RF433Mhz.enableTransmit(0);
}

void loop() {
  delay(200);

  double l;
  l = 1 / (double)transmission_interval;
  double k = (ran_expo(l) * 10);

  LECTURA_DS18B20();
  HUMEDAD = analogRead(A1);
  unsigned long DATO = 0;
  DATO = TEMPERATURA + HUMEDAD * 1024 + NODO * 1048576;

  String DATO_BINARIO;
  DATO_BINARIO = LONG2BIN(DATO);

  char ARREGLO_BINARIO[DATO_BINARIO.length() + 1];
  DATO_BINARIO.toCharArray(ARREGLO_BINARIO, DATO_BINARIO.length() + 1);

  RF433Mhz.send(ARREGLO_BINARIO);
  snore(k);
}

double ran_expo(double lambda) {
  double u;
  u = rand() / (RAND_MAX + 1.0);
  return -log(1 - u) / lambda;
}

String LONG2BIN (unsigned long nb) {
  int   i = 21;
  String  bin = "";
  while (i >= 0) {
    if ((nb >> i) & 1) bin = bin + "1";
    else bin = bin + "0";
    --i;
  }
  return bin;
}
