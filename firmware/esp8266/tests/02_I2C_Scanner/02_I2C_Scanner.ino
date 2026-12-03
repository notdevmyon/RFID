// NodeMCU-style default: SDA=D2, SCL=D1.
// Change these constants only after confirming your board pin labels.

#include <Wire.h>

const uint8_t I2C_SDA_PIN = D2;
const uint8_t I2C_SCL_PIN = D1;

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Serial.println();
  Serial.println("I2C SCANNER");
}

void loop() {
  uint8_t found = 0;
  Serial.println("Scanning I2C bus...");

  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at 0x");
      if (address < 16) Serial.print('0');
      Serial.println(address, HEX);
      found++;
    }
    delay(2);
  }

  if (found == 0) {
    Serial.println("No I2C devices found. Check power, GND, SDA and SCL.");
  } else {
    Serial.print("Devices found: ");
    Serial.println(found);
    Serial.println("Use the LCD address shown above in config.h.");
  }

  delay(5000);
}
