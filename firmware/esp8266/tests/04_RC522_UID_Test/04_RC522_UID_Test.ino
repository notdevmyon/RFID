// Requires the MFRC522 library.
// Default assumes NodeMCU-style ESP8266 pins:
// RC522 SDA/SS=D8, RST=D0, SCK=D5, MISO=D6, MOSI=D7, VCC=3.3V.

#include <SPI.h>
#include <MFRC522.h>

const uint8_t RFID_SS_PIN = D8;
const uint8_t RFID_RST_PIN = D0;

MFRC522 reader(RFID_SS_PIN, RFID_RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  reader.PCD_Init();
  delay(50);

  Serial.println();
  Serial.println("RC522 UID TEST");
  Serial.print("Version register: 0x");
  Serial.println(reader.PCD_ReadRegister(reader.VersionReg), HEX);
  Serial.println("Tap one RFID card/tag.");
}

void loop() {
  if (!reader.PICC_IsNewCardPresent()) {
    delay(30);
    return;
  }

  if (!reader.PICC_ReadCardSerial()) {
    delay(30);
    return;
  }

  Serial.print("UID: ");
  for (byte i = 0; i < reader.uid.size; i++) {
    if (reader.uid.uidByte[i] < 0x10) Serial.print('0');
    Serial.print(reader.uid.uidByte[i], HEX);
  }
  Serial.println();

  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();
  delay(1200);
}
