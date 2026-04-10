#include <Wire.h>
#include <Adafruit_PN532.h>

// Definición de pines para I2C en ESP32
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_PN532 nfc(SDA_PIN, SCL_PIN);

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  nfc.begin();

  uint32_t versiondata = nfc.getFirmwareVersion();
  if (! versiondata) {
    Serial.println("No se encontró el módulo PN532");
    while (1);
  }
  
  // Configura el módulo para leer etiquetas RFID
  nfc.SAMConfig();
  Serial.println("Esperando tarjeta para conversión de bases...");
}

void loop(void) {
  uint8_t success;
  uint8_t uid[] = { 0, 0, 0, 0, 0, 0, 0 }; 
  uint8_t uidLength; 

  success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength);

  if (success) {
    Serial.println("\n--- NUEVA LECTURA DETECTADA ---");

    // 1. SALIDA HEXADECIMAL (Base 16)
    // Se recorre el arreglo y se imprime cada byte en formato HEX
    Serial.print("HEX: ");
    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10) Serial.print("0"); // Formato estético
      Serial.print(uid[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    // 2. SALIDA DECIMAL (Base 10)
    // Convertimos los bytes leídos a un número decimal largo
    unsigned long cardID = 0;
    for (uint8_t i = 0; i < uidLength; i++) {
      cardID = (cardID << 8) | uid[i];
    }
    Serial.print("DEC: ");
    Serial.println(cardID);

    // 3. SALIDA BINARIA (Base 2)
    // Se procesa cada byte para mostrar su representación en bits
    Serial.print("BIN: ");
    for (int i = 0; i < uidLength; i++) {
      for (int bit = 7; bit >= 0; bit--) {
        Serial.print(bitRead(uid[i], bit));
      }
      Serial.print(" ");
    }
    Serial.println("\n-------------------------------");

    delay(2000); // Evita lecturas múltiples consecutivas
  }
}