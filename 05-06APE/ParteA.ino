#include <Arduino.h>

#define SIMULACION 0     // 0: ESP32 real; 1: Wokwi
#define MEDIR_TABLA 0    // 0: grafica; 1: minimos y maximos

const int PIN_LM35 = 34;
const int N = 10;        // Probar 10, 1 y 30
const unsigned long TS = 100;

float muestras[N] = {0}, suma = 0;
int indice = 0, cantidad = 0;
unsigned long anterior = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LM35, INPUT);
  analogReadResolution(12);
  analogSetAttenuation(ADC_0db);
}

void loop() {
  unsigned long ahora = millis();
  if (ahora - anterior < TS) return;
  anterior = ahora;

#if SIMULACION
  float mV = analogRead(PIN_LM35) * 5000.0f / 4095.0f;
#else
  float mV = analogReadMilliVolts(PIN_LM35);
#endif

  float cruda = mV / 10.0f;
  suma -= muestras[indice];
  muestras[indice] = cruda;
  suma += cruda;
  indice = (indice + 1) % N;
  if (cantidad < N) cantidad++;
  float filtrada = suma / cantidad;

#if MEDIR_TABLA
  static int total = 0;
  static float cMin, cMax, fMin, fMax;

  if (cantidad == N && total < 100) {
    if (total == 0) {
      cMin = cMax = cruda;
      fMin = fMax = filtrada;
    }

    cMin = min(cMin, cruda);
    cMax = max(cMax, cruda);
    fMin = min(fMin, filtrada);
    fMax = max(fMax, filtrada);

    if (++total == 100) {
      Serial.print("N: ");
      Serial.println(N);
      Serial.print("Cruda minima: ");
      Serial.println(cMin, 2);
      Serial.print("Cruda maxima: ");
      Serial.println(cMax, 2);
      Serial.print("Filtrada minima: ");
      Serial.println(fMin, 2);
      Serial.print("Filtrada maxima: ");
      Serial.println(fMax, 2);
    }
  }
#else
  Serial.print("T_cruda:");
  Serial.print(cruda, 2);
  Serial.print(",T_filtrada:");
  Serial.println(filtrada, 2);
#endif
}
