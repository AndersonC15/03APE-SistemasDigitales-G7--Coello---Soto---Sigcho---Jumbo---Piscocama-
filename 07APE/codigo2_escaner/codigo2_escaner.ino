// APE 7 - Código 2: escáner del bus I2C 
// Placa: DOIT ESP32 DEVKIT V1 | Paquete esp32 de Espressif 3.x | Librería: Wire (viene con el paquete) 
// Pines: SDA = GPIO21, SCL = GPIO22 
 
#include <Wire.h> 
 
#define PIN_SDA 21 
#define PIN_SCL 22 
 
void setup() { 
  Serial.begin(115200); 
  delay(500); 
  Wire.begin(PIN_SDA, PIN_SCL);   // el ESP32 inicia el bus como maestro 
  Serial.println("APE 7 - Parte B: escaner I2C"); 
} 
 
void loop() { 
  int encontrados = 0; 
  for (byte dir = 1; dir < 127; dir++) { 
    Wire.beginTransmission(dir);           // START + dirección + bit de escribir 
    byte error = Wire.endTransmission();   // STOP; devuelve 0 si alguien respondió ACK 
    if (error == 0) { 
      Serial.printf("Dispositivo encontrado en 0x%02X\n", dir); 
      encontrados++; 
    } 
  } 
  if (encontrados == 0) { 
    Serial.println("No se encontro ningun dispositivo. Revisen cables y GND."); 
  } 
  Serial.println("----"); 
  delay(3000);   // repite el escaneo cada 3 segundos 
}
