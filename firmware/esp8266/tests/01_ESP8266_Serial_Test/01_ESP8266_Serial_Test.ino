// Upload this first. It verifies that the board can compile, upload and
// communicate over the USB serial connection. No external modules required.

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("ESP8266 SERIAL TEST");
  Serial.println("If this text appears, Serial Monitor is working.");
  Serial.print("Chip ID: ");
  Serial.println(ESP.getChipId(), HEX);
  Serial.print("Flash size: ");
  Serial.println(ESP.getFlashChipSize());
}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 2000) {
    lastPrint = millis();
    Serial.println("ESP8266 is running.");
  }
}
