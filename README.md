# RFID Attendance System

A school-scale RFID attendance prototype built around an ESP8266, MFRC522 RFID reader, I2C LCD, buzzer, and Google Sheets through Google Apps Script.

## Project status

- Hardware: components collected; exact wiring and individual tests still need verification.
- Firmware: coding has started but is not working yet; existing source has not been uploaded to this repository.
- Backend: Google Apps Script source has not yet been supplied or implemented here.
- Development environment: not selected or installed yet.
- Hardware tests: none marked as passed yet.

## Start here

1. Read [PROJECT-DIARY.md](PROJECT-DIARY.md) for the latest project state and work history.
2. Read [Project overview](docs/PROJECT-OVERVIEW.md).
3. Follow [Development setup](docs/DEVELOPMENT-SETUP.md).
4. Check [Hardware connections](docs/HARDWARE-CONNECTIONS.md) before wiring.
5. Review [Google Sheets structure](docs/GOOGLE-SHEETS-STRUCTURE.md) and [Apps Script backend notes](docs/APPS-SCRIPT-DOCUMENTATION.md).
6. Record real test outcomes in [Test results](testing/TEST-RESULTS.md).
7. Record problems in [Troubleshooting](docs/TROUBLESHOOTING.md).

## Fixed hardware

ESP8266 (Wi-Fi), MFRC522/RC522 RFID reader, RFID cards, I2C LCD, buzzer, breadboard, jumper wires, and USB printer cable.

No hardware replacements or major scope changes without team approval.

## Important

Do not commit Wi-Fi passwords, Google credentials, API secrets, real email addresses, or personal employee/student data. Use placeholders and synthetic test data in examples.
