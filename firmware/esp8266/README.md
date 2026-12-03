# ESP8266 Firmware

## Folder layout

- `RFID_Attendance/` — integrated attendance firmware.
- `tests/01_ESP8266_Serial_Test/` — USB, upload and Serial Monitor test.
- `tests/02_I2C_Scanner/` — finds connected I2C devices and the LCD address.
- `tests/03_LCD_Test/` — checks the LCD after its address is known.
- `tests/04_RC522_UID_Test/` — prints RFID card UIDs.
- `tests/05_Buzzer_Test/` — checks buzzer output.

Each test is a separate Arduino sketch. Open the folder containing the matching `.ino` file.

## Arduino IDE libraries

Install these using Library Manager:
- **MFRC522** — RFID reader library.
- **LiquidCrystal I2C** — LCD library exposing `LiquidCrystal_I2C.h` and `lcd.init()`.
- **ArduinoJson** — JSON serialization and parsing.

The ESP8266 Arduino core supplies Wi-Fi, SPI, I2C, HTTPClient and BearSSL support. Install the ESP8266 board package through Boards Manager using the official ESP8266 Arduino Core documentation.

## Integrated firmware setup

1. Open `RFID_Attendance/RFID_Attendance.ino`.
2. Copy `config.example.h` to a new file named `config.h` in the same folder.
3. Fill in Wi-Fi SSID/password, Apps Script Web App URL and API key.
4. Select the exact ESP8266 board and port.
5. Compile first. Upload only after the board and wiring are verified.

The local `config.h` is Git-ignored and must not be uploaded to GitHub.

## Default NodeMCU-style pin assumptions

| ESP8266 label | GPIO | Connected signal |
|---|---:|---|
| D8 | 15 | RC522 SDA/SS |
| D0 | 16 | RC522 RST |
| D5 | 14 | RC522 SCK |
| D6 | 12 | RC522 MISO |
| D7 | 13 | RC522 MOSI |
| D2 | 4 | LCD SDA |
| D1 | 5 | LCD SCL |
| D4 | 2 | Buzzer signal |

These are provisional defaults for a NodeMCU/Wemos-style ESP8266 board, not a verified pinout for the team's physical board. Confirm labels before wiring. The RC522 is a 3.3V device; do not power it from 5V.

## Important current limitations

- The firmware expects an active or passive piezo-style buzzer compatible with a GPIO tone signal. Confirm the actual buzzer type/rating.
- LCD I2C address defaults to 0x27. Run the I2C scanner and change `LCD_I2C_ADDRESS` if necessary.
- The main firmware currently uses BearSSL `setInsecure()` to simplify the first Apps Script connection test. HTTPS traffic is encrypted, but the server certificate is not verified. Use only a trusted network and synthetic test records until CA validation is added.
- The firmware does not keep an offline attendance queue. If Wi-Fi or the backend is unavailable, it displays an error and does not claim attendance was saved.
- The backend has a configurable per-card scan cooldown. Confirm the chosen behavior during testing.

## Suggested school test order

1. `01_ESP8266_Serial_Test`
2. `02_I2C_Scanner`
3. `03_LCD_Test`
4. `04_RC522_UID_Test`
5. `05_Buzzer_Test`
6. Integrated attendance firmware

Record the exact compile errors, Serial Monitor output, scanned test UIDs and result in `testing/TEST-RESULTS.md`. Use synthetic employee records only.
