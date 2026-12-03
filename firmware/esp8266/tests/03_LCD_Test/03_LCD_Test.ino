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
  lcd.print("ATTENDANCE HUB");
  lcd.setCursor(0, 1);
  lcd.print("LCD TEST READY");
  Serial.println("LCD test started.");
}

void loop() {
}
