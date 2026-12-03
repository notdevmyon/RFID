// Default assumes a small piezo buzzer on D4 of a NodeMCU-style board.
// Do not connect a high-current buzzer directly to an ESP8266 GPIO.

const uint8_t BUZZER_PIN = D4;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);
  Serial.println("Buzzer test: two short tones.");
  tone(BUZZER_PIN, 2000, 150);
  delay(250);
  tone(BUZZER_PIN, 1200, 250);
  delay(350);
  noTone(BUZZER_PIN);
  Serial.println("Buzzer test finished.");
}

void loop() {
}
