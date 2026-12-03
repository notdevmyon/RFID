# ESP8266 Firmware

## Project files

- `RFID_Attendance/` — integrated attendance firmware.
- `tests/01_ESP8266_Serial_Test/` — USB, upload and Serial Monitor test.
- `tests/02_I2C_Scanner/` — finds the connected I2C address.
- `tests/03_LCD_Test/` — checks the LCD.
- `tests/04_RC522_UID_Test/` — prints card UIDs.
- `tests/05_Buzzer_Test/` — checks buzzer output.

## Start here

1. Read [the easy installation guide](../../docs/INSTALLATION-AND-FIRST-TEST.md).
2. Read [the breadboard guide](../../docs/BREADBOARD-SETUP.md).
3. Run the diagnostic sketches in order.
4. Open the integrated sketch only after individual tests pass.

## Required Arduino libraries

- MFRC522 by miguelbalboa.
- LiquidCrystal I2C by Frank de Brabander, with `LiquidCrystal_I2C.h` and `lcd.init()`.
- ArduinoJson 7.x.

The ESP8266 Arduino core supplies Wi-Fi, SPI, I2C, HTTPClient and BearSSL.

## Integrated firmware setup

Copy `config.example.h` to `config.h` in the same folder. Enter the Wi-Fi name/password, deployed Apps Script URL and matching API key. The local `config.h` is Git-ignored and must not be uploaded to GitHub.

## Default NodeMCU pin plan

| ESP8266 label | GPIO | Signal |
|---|---:|---|
| D8 | 15 | RC522 SDA/SS |
| D0 | 16 | RC522 RST |
| D5 | 14 | RC522 SCK |
| D6 | 12 | RC522 MISO |
| D7 | 13 | RC522 MOSI |
| D2 | 4 | LCD SDA |
| D1 | 5 | LCD SCL |
| D4 | 2 | Buzzer signal |

This is a NodeMCU-style pin map. Check the physical board before wiring. RC522 power is 3.3V only. The LCD voltage and buzzer type still need confirmation.

## LCD messages

The integrated firmware uses short status messages sized for a 16x2 LCD, such as ATTENDANCE HUB, CHECK-IN SAVED, CHECK-OUT SAVED, CARD NOT FOUND and PLEASE WAIT. The second line displays a short response from Apps Script.

## Current limitations

- Firmware uses BearSSL `setInsecure()` for the first Apps Script demonstration. HTTPS is encrypted but the server certificate is not authenticated. Use a trusted network and synthetic records until CA validation is implemented.
- There is no offline attendance queue.
- The backend supports one check-in and one check-out per UID per date.
- Demo Mode changes the required duration; it does not simulate timestamps.
- Email warnings are disabled by default.

Source files have had code comments removed as requested. Explanations are kept in the documentation.
