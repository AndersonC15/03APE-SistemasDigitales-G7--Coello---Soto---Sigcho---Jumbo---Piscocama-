// APE 7 - Código 1: UART (dos UART del mismo ESP32) 
// Placa: DOIT ESP32 DEVKIT V1 | Paquete esp32 de Espressif 3.x | Sin librerías externas 
// Cable: GPIO4 (TX de UART1) -> GPIO16 (RX de UART2) 
#define PIN_TX1 4    
// UART1 transmite por aquí 
#define PIN_RX1 26   // UART1 no recibe nada (pin sin cable) 
#define PIN_RX2 16   // UART2 recibe por aquí 
#define PIN_TX2 17   // UART2 no transmite nada (pin sin cable) 
const long BAUD_TX = 9600;   // velocidad del transmisor (UART1) 
const long BAUD_RX = 9600;   // velocidad del receptor (UART2) 
int numeroMensaje = 0; 
void setup() { 
Serial.begin(115200);                                  
// UART0: Monitor Serie 
Serial1.begin(BAUD_TX, SERIAL_8N1, PIN_RX1, PIN_TX1);  // transmisor 
Serial2.begin(BAUD_RX, SERIAL_8N1, PIN_RX2, PIN_TX2);  // receptor 
delay(500); 
Serial.println("APE 7 - Parte A: UART"); 
Serial.printf("Transmisor a %ld baudios, receptor a %ld baudios\n", BAUD_TX, BAUD_RX); 
} 
void loop() { 
numeroMensaje++; 
String mensaje = "Hola UNL " + String(numeroMensaje); 
unsigned long t0 = micros(); 
Serial1.print(mensaje);   
// los bytes salen por el GPIO4 
Serial1.flush();          
// espera a que salga el último bit 
unsigned long t1 = micros(); 
delay(20);                
// margen para que el receptor guarde todo 
Serial.print("Enviado:  "); 
Serial.println(mensaje); 
Serial.print("Recibido: "); 
while (Serial2.available() > 0) {   // ¿hay bytes en el buffer? 
char c = Serial2.read();          
// saca un byte del buffer 
Serial.print(c); 
} 
Serial.println(); 
Serial.printf("Bytes: %d | Tiempo de envio: %lu us\n\n", mensaje.length(), t1 - t0); 
delay(2000); 
}
