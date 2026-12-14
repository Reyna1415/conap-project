// ******************* TERMÓMETRO**************************
//**********************VARIABLES**************************
const byte BTN_CANAL = 7;
const byte BTN_GUARDAR = 6;
bool ESTADO_CANAL = false;
bool ESTADO_GUARDAR = false;
short CANALES = 1;
int TEMP_DS18B20, HUMEDAD, DATHUM;
short NODO;
float TEMPERATURA;
bool INICIO = false;
bool INICIO_2 = false;
bool ESTADO_SD = false;
long DATO[3];

//**********************RF433Mhz***************************
#include <RCSwitch.h>
RCSwitch RF422Mhz = RCSwitch();

int BITS(unsigned long num, int x, int y) {
  return (((1 << x) - 1) & (num >> (y - 1)));
}

//*******************CONFIGURACIÓN LCD********************
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

void SETUP_LCD() {
  lcd.begin(16, 2);
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("   Iniciando    ");
  lcd.setCursor(0, 1);
  lcd.print("  Dispositivo   ");
  Serial.println("Iniciando");
}

//*******************CONFIGURACIÓN RTC*********************
#include <RTClib.h>
RTC_DS3231 RTC;
int DIA, MES, YEAR, HORA, MINUTO, SEGUNDO;

void SETUP_RTC() {
  if (RTC.begin()) {  // Módulo RTC sin comunicaicón
    if (RTC.lostPower()) {
      RTC.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }
  //EN CASO DE CONFIGURAR TIEMPO SOLO SE EJECUTA UNA VEZ:
  //RTC.adjust(DateTime(F(__DATE__), F(__TIME__)));
}


//*******************CONFIGURACIÓN SD**********************
#include <SPI.h>
#include <SD.h>
File ARCHIVO;

void SETUP_SD() {
  if (SD.begin(24)) {
    ESTADO_SD = true;
    if (!SD.exists("CONAP.txt")) {
      // No existe archivo, creando archivo CONAP.txt
      ARCHIVO = SD.open("CONAP.txt", FILE_WRITE);
      ARCHIVO.close();
    }
  }
}

void LECTURA_RTC() {
  DateTime now = RTC.now();
  DIA = now.day();
  MES = now.month();
  YEAR = now.year();
  HORA = now.hour();
  MINUTO = now.minute();
  SEGUNDO = now.second();
  return DIA, MES, YEAR, HORA, MINUTO, SEGUNDO;
}

void _OLED(float TEMP_OLED, int HUM_OLED) {
  lcd.setCursor(0, 1);
  lcd.print(TEMP_OLED);
  lcd.print((char)223);
  lcd.print("C     ");
  lcd.setCursor(12, 1);
  lcd.print(HUM_OLED);
  lcd.print("%    ");
  Serial.println(TEMP_OLED);
  Serial.println(HUM_OLED);
}

void ESCRITURA_SD(short NUM, float TEMP_SD, int HUM_SD, int FECHA_SD, int MES_SD, int YEAR_SD, int HORA_SD, int MINUTO_SD, int SEGUNDO_SD) {
  if (ESTADO_SD == false) {
    lcd.setCursor(0, 1);
    lcd.print("Buscando memoria");
    Serial.println("Buscando Memoria");
    SETUP_SD();
  }
  ARCHIVO = SD.open("CONAP.txt", FILE_WRITE);
  if (!ARCHIVO) {
    lcd.setCursor(0, 1);
    lcd.print("   Sin memoria  ");
    Serial.println("Sin Memoria");
    delay(500);
    ESTADO_SD = false;
  } else {
    ARCHIVO = SD.open("CONAP.txt", FILE_WRITE);
    ARCHIVO.print(NUM);
    ARCHIVO.print(",");
    ARCHIVO.print(TEMP_SD);
    ARCHIVO.print("°C,");
    ARCHIVO.print(HUM_SD);
    ARCHIVO.print("%,");
    ARCHIVO.print(FECHA_SD);
    ARCHIVO.print("/");
    ARCHIVO.print(MES_SD);
    ARCHIVO.print("/");
    ARCHIVO.print(YEAR_SD);
    ARCHIVO.print(",");
    ARCHIVO.print(HORA_SD);
    ARCHIVO.print(":");
    ARCHIVO.print(MINUTO_SD);
    ARCHIVO.print(":");
    ARCHIVO.println(SEGUNDO_SD);
    ARCHIVO.close();
    lcd.setCursor(0, 1);
    lcd.print("    Guardado    ");
    Serial.println("Guardado");
    delay(500);
  }
}

//*******************************************
void setup(void) {
  Serial.begin(9600);
  SETUP_LCD();
  pinMode(BTN_CANAL, INPUT);
  pinMode(BTN_GUARDAR, INPUT);
  RF422Mhz.enableReceive(4);
  SETUP_RTC();
  SETUP_SD();
  lcd.setCursor(0, 0);
  lcd.print("Bienvenido CONAP");
  lcd.setCursor(0, 1);
  lcd.print("    Listo! :)   ");
  Serial.println("Listo! :)");
}

void loop(void) {
  if (digitalRead(BTN_CANAL) == LOW && INICIO == false) INICIO = true;
  if (INICIO == true) {
    if (INICIO_2 == false) {
      lcd.setCursor(0, 0);
      lcd.print("    CANAL 1     ");
      Serial.println("CANAL 1");
      delay(300);
      INICIO_2 = true;
    }
    if (digitalRead(BTN_CANAL) == LOW) ESTADO_CANAL = true;
    if (digitalRead(BTN_CANAL) == HIGH && ESTADO_CANAL == true) {
      CANALES++;
      if (CANALES == 4) CANALES = 1;
      switch (CANALES) {
        case 1:
          lcd.setCursor(0, 0);
          lcd.print("    CANAL 1     ");
          Serial.println("CANAL 1");
          break;
        case 2:
          lcd.setCursor(0, 0);
          lcd.print("    CANAL 2     ");
          Serial.println("CANAL 2");
          break;
        case 3:
          lcd.setCursor(0, 0);
          lcd.print("    CANAL 3     ");
          Serial.println("CANAL 3");
          break;
      }
      delay(300);
      ESTADO_CANAL = false;
    }

    if (RF422Mhz.available()) {
      Serial.println(RF422Mhz.getReceivedValue());
      NODO = BITS(RF422Mhz.getReceivedValue(), 2, 21);
      switch (NODO) {
        case 1:
          DATO[0] = RF422Mhz.getReceivedValue();
          break;
        case 2:
          DATO[1] = RF422Mhz.getReceivedValue();
          break;
        case 3:
          DATO[2] = RF422Mhz.getReceivedValue();
          break;
      }
      RF422Mhz.resetAvailable();
    }

    switch (CANALES) {
      case 1:
        PRINCIPAL(DATO[0], 1);
        break;
      case 2:
        PRINCIPAL(DATO[1], 2);
        break;
      case 3:
        PRINCIPAL(DATO[2], 3);
        break;
    }
  }
}


void PRINCIPAL(long X, short Y) {
  TEMP_DS18B20 = BITS(X, 10, 1);
  HUMEDAD = BITS(X, 10, 11);
  if (TEMP_DS18B20 == 0 && HUMEDAD == 0) {
    lcd.setCursor(0, 1);
    lcd.print("   Sin datos    ");
    Serial.println("Sin señal");
  } else {
    TEMPERATURA = (float)TEMP_DS18B20 / 16.0;
    switch (Y) {
      case 1:
        DATHUM = map(HUMEDAD, 338, 689, 100, 0); // ESTACA 1
        Serial.print("HUMEDAD 1: ");
        Serial.println(HUMEDAD);        
        break;
      case 2:
        DATHUM = map(HUMEDAD, 318, 612, 100, 0); // ESTACA 2
        Serial.print("HUMEDAD 2: ");
        Serial.println(HUMEDAD);        
        break;
      case 3:
        DATHUM = map(HUMEDAD, 310, 457, 100, 0); // ESTACA 3
        Serial.print("HUMEDAD 3: ");
        Serial.println(HUMEDAD);        
        break;
    }
    if (DATHUM > 100) DATHUM = 100;
    if (DATHUM < 0) DATHUM = 0; 
    _OLED(TEMPERATURA, DATHUM);
    if (digitalRead(BTN_GUARDAR) == LOW) ESTADO_GUARDAR = true;
    if (digitalRead(BTN_GUARDAR) == HIGH && ESTADO_GUARDAR == true) {
      LECTURA_RTC();
      ESCRITURA_SD(Y, TEMPERATURA, DATHUM, DIA, MES, YEAR, HORA, MINUTO, SEGUNDO);
      ESTADO_GUARDAR = false;
    }
  }
}
