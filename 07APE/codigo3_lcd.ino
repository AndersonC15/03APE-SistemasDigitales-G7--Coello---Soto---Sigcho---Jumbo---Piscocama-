// APE 7 - Código 3: LCD 16x2 por I2C 
// Placa: DOIT ESP32 DEVKIT V1 | Paquete esp32 de Espressif 3.x 
// Librerías: Wire (viene con el paquete) y LiquidCrystal I2C (Frank de Brabander) 
// Pines: SDA = GPIO21, SCL = GPIO22 
 
#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 
 
#define PIN_SDA 21 
#define PIN_SCL 22 
#define DIR_LCD 0x27   // cámbienla por la dirección que mostró el Código 2 
 
LiquidCrystal_I2C lcd(DIR_LCD, 16, 2);   // dirección, columnas, filas 
int contador = 0; 
 
void setup() { 
  Serial.begin(115200); 
  Wire.begin(PIN_SDA, PIN_SCL); 
  lcd.init();          // configura la LCD (envía varios bytes por I2C) 
  lcd.backlight();     // enciende la luz de fondo 
  lcd.setCursor(0, 0); // columna 0, fila 0 
  lcd.print("APE 7 - I2C"); 
  lcd.setCursor(0, 1); // columna 0, fila 1 
  lcd.print("Contador:"); 
} 
 
void loop() { 
  lcd.setCursor(10, 1); 
  lcd.print("      ");   // borra el número anterior 
  lcd.setCursor(10, 1); 
  lcd.print(contador); 
  Serial.printf("Contador = %d\n", contador); 
  contador++; 
  delay(1000); 
}
