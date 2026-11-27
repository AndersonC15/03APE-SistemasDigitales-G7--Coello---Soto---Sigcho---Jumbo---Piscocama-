#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SIMULACION 0  // 0: ESP32 fisico, 1: Wokwi

const int PIN_LM35 = 34, PIN_LED = 19;
const int N = 10;
const unsigned long TS = 100, TS_LCD = 500;
const float T_ON = 28.0, T_OFF = 26.0;

LiquidCrystal_I2C lcd(0x27, 16, 2); // Ajustar segun Parte B
byte grado[8] = {0b00110, 0b01001, 0b01001, 0b00110,
                 0, 0, 0, 0};

float muestras[N] = {0}, suma = 0;
int indice = 0, cantidad = 0;
float temperaturaFiltrada = 0;
bool alarma = false;
unsigned long tiempoAnterior = 0, tiempoAnteriorLCD = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LM35, INPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  analogReadResolution(12);
  analogSetAttenuation(ADC_0db);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, grado);

  Serial.println("===== PARTE C =====");
  Serial.print("Umbral ON: ");
  Serial.println(T_ON, 2);
  Serial.print("Umbral OFF: ");
  Serial.println(T_OFF, 2);
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - tiempoAnterior >= TS) {
    tiempoAnterior = ahora;

#if SIMULACION
    float mV = analogRead(PIN_LM35) * 5000.0 / 4095.0;
#else
    float mV = analogReadMilliVolts(PIN_LM35);
#endif

    float temperaturaCruda = mV / 10.0;
    suma -= muestras[indice];
    muestras[indice] = temperaturaCruda;
    suma += muestras[indice];
    indice = (indice + 1) % N;
    if (cantidad < N) cantidad++;
    temperaturaFiltrada = suma / cantidad;

    bool anterior = alarma;
    if (!alarma && temperaturaFiltrada >= T_ON) alarma = true;
    else if (alarma && temperaturaFiltrada <= T_OFF) alarma = false;
    digitalWrite(PIN_LED, alarma ? HIGH : LOW);

    if (alarma != anterior) {
      Serial.print(alarma ? "Alarma ENCENDIDA a: " :
                            "Alarma APAGADA a: ");
      Serial.print(temperaturaFiltrada, 2);
      Serial.println(" C");
    }
  }

  if (cantidad > 0 && ahora - tiempoAnteriorLCD >= TS_LCD) {
    tiempoAnteriorLCD = ahora;
    char texto[17];
    snprintf(texto, sizeof(texto), "Temp:%5.1f", temperaturaFiltrada);
    lcd.setCursor(0, 0);
    lcd.print(texto);
    lcd.write((uint8_t)0);
    lcd.print("C    ");
    lcd.setCursor(0, 1);
    lcd.print(alarma ? "Alarma: SI      " : "Alarma: NO      ");
  }
}
