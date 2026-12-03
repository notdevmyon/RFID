// Requires LiquidCrystal_I2C library.
// Default assumes a 16x2 LCD at I2C address 0x27.
// Run the I2C scanner first and change LCD_ADDRESS if needed.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t LCD_SDA_PIN = D2;
const uint8_t LCD_SCL_PIN = D1;
const uint8_t LCD_ADDRESS = 0x27;

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

void setup() {
  Serial.begin(115200);
  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LCD test passed?");
  lcd.setCursor(0, 1);
  lcd.print("I2C address 0x27");

  Serial.println("LCD test sketch started.");
  Serial.println("If the display is blank, check contrast and the detected I2C address.");
}

void loop() {
}
