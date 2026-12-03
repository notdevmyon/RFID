void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("ESP8266 SERIAL TEST");
  Serial.println("Serial Monitor is ready.");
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
