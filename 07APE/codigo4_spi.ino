// APE 7 - Código 4: lazo SPI (MOSI -> MISO) 
// Placa: DOIT ESP32 DEVKIT V1 | Paquete esp32 de Espressif 3.x | Librería: SPI (viene con el paquete) 
// Cable: GPIO23 (MOSI) -> GPIO19 (MISO). GPIO18 (SCK) y GPIO5 (CS) sin cable. 
#include <SPI.h> 
#define PIN_SCK  18 
#define PIN_MISO 19 
#define PIN_MOSI 23 
#define PIN_CS    
5 
const uint32_t FRECUENCIA = 1000000;            
// reloj SPI: 1 MHz 
byte datos[] = {0x41, 0x55, 0xAA, 0x0F, 0xF0};  // 'A' y cuatro patrones de prueba 
const int N = sizeof(datos); 
void setup() { 
Serial.begin(115200); 
delay(500); 
pinMode(PIN_CS, OUTPUT); 
digitalWrite(PIN_CS, HIGH);   // CS en reposo: ningún esclavo seleccionado 
SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS); 
Serial.println("APE 7 - Parte C: lazo SPI"); 
} 
void loop() { 
int iguales = 0; 
SPI.beginTransaction(SPISettings(FRECUENCIA, MSBFIRST, SPI_MODE0));  // velocidad, orden, modo 
digitalWrite(PIN_CS, LOW);    
// "te toco el hombro" 
for (int i = 0; i < N; i++) { 
byte recibido = SPI.transfer(datos[i]);   // envía un byte y recibe otro a la vez 
Serial.printf("Enviado 0x%02X -> recibido 0x%02X\n", datos[i], recibido); 
if (recibido == datos[i]) iguales++; 
} 
digitalWrite(PIN_CS, HIGH);   // fin de la conversación 
SPI.endTransaction(); 
Serial.printf("Coinciden %d de %d bytes\n\n", iguales, N); 
delay(2000); 
}
