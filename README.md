# RFID Attendance System

A school-scale RFID attendance prototype built around an ESP8266, MFRC522 RFID reader, I2C LCD, buzzer, and Google Sheets.

## Project status

- Hardware: components collected; exact wiring and individual tests still need verification.
- Firmware: coding has started but is not working yet; existing source has not been uploaded to this repository.
- Backend: Google Apps Script and spreadsheet integration need inspection/implementation.
- Development environment: not selected or installed yet.

## Documentation

- [Project diary](PROJECT-DIARY.md)
- [Project overview](docs/PROJECT-OVERVIEW.md)
- [Hardware connections](docs/HARDWARE-CONNECTIONS.md)
- [Spreadsheet design](docs/GOOGLE-SHEETS-STRUCTURE.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)

## Fixed hardware

ESP8266 (Wi-Fi), MFRC522/RC522 RFID reader, RFID cards, I2C LCD, buzzer, breadboard, jumper wires, and USB printer cable.

No hardware replacements or major scope changes without team approval.

## Important

Do not commit Wi-Fi passwords, Google credentials, API secrets, personal employee/student data, or real email addresses. Use placeholders in examples.
