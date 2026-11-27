#include <Arduino.h>
#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  delay(1000);

  Serial.println("===== ESCANER I2C =====");
  int dispositivos = 0;

  for (int direccion = 1; direccion <= 126; direccion++) {
    Wire.beginTransmission(direccion);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Dispositivo encontrado en: 0x");
      if (direccion < 16) Serial.print("0");
      Serial.println(direccion, HEX);
      dispositivos++;
    }
  }

  if (dispositivos == 0) {
    Serial.println("No se encontraron dispositivos.");
  }

  Serial.print("Total de dispositivos: ");
  Serial.println(dispositivos);
  Serial.println("Escaneo finalizado.");
  Serial.println("=======================");
}

void loop() {
}
