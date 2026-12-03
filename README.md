# RFID Attendance System

A school-scale RFID attendance prototype using an ESP8266, MFRC522 RFID reader, I2C LCD, buzzer, Google Apps Script and Google Sheets.

## Current status

- **Code baseline:** Initial ESP8266 firmware, diagnostic sketches and Apps Script backend have been added.
- **Hardware:** Components are available, but the exact ESP8266 board and module pin labels have not been confirmed.
- **Verification:** Source has not yet been compiled or tested on the team's physical hardware. Do not treat it as hardware-verified.
- **Development environment:** Arduino IDE 2 is recommended; installation is still pending.
- **Existing code:** The earlier unfinished sketch was not present in the repository when inspected. The new starter baseline has not been merged with it.

## Start here

1. Read [PROJECT-DIARY.md](PROJECT-DIARY.md) for current status and history.
2. Follow [Development setup](docs/DEVELOPMENT-SETUP.md).
3. Read [ESP8266 firmware guide](firmware/esp8266/README.md).
4. Review [Hardware connections](docs/HARDWARE-CONNECTIONS.md) before wiring.
5. Follow [Apps Script setup](backend/apps-script/README.md).
6. Review [Google Sheets structure](docs/GOOGLE-SHEETS-STRUCTURE.md).
7. Record actual results in [Test results](testing/TEST-RESULTS.md).

## Source code

- [Integrated ESP8266 sketch](firmware/esp8266/RFID_Attendance/RFID_Attendance.ino)
- [Local firmware config template](firmware/esp8266/RFID_Attendance/config.example.h)
- [Hardware diagnostic sketches](firmware/esp8266/tests/)
- [Google Apps Script backend](backend/apps-script/Code.gs)
- [Apps Script deployment guide](backend/apps-script/README.md)

## Fixed hardware

ESP8266 (Wi-Fi), MFRC522/RC522 RFID reader, RFID cards, I2C LCD, buzzer, breadboard, jumper wires, and USB printer cable.

No hardware replacements or major scope changes without team approval.

## Important safety and privacy notes

- RC522 uses 3.3V. Never connect its VCC to 5V.
- The default GPIO map assumes a NodeMCU/Wemos-style ESP8266. Confirm the physical board before wiring.
- LCD I2C signal voltage and buzzer current/type need to be checked before final wiring.
- Do not commit Wi-Fi passwords, Google credentials, API keys, real email addresses, or personal employee/student data. The local firmware `config.h` is Git-ignored.
- Initial HTTPS code does not validate the server certificate. Use a trusted network and synthetic test data only until certificate validation is configured.
