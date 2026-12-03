# Project Overview

## Goal

Build a school-scale RFID attendance prototype. An ESP8266 reads RFID cards and communicates over Wi-Fi with a Google Apps Script web app. Apps Script reads and writes a Google Spreadsheet used as the project's storage and management interface.

This is a school demonstration, not a production workforce attendance platform.

## Fixed hardware

- ESP8266 Wi-Fi development board
- MFRC522 / RC522 RFID reader
- RFID cards
- I2C LCD
- Buzzer
- Breadboard
- Jumper wires
- USB printer cable

Do not recommend hardware replacement or major hardware changes without asking the team.

## Architecture

```text
RFID Card
   |
   v
MFRC522 Reader --SPI--> ESP8266
                          |       |
                       I2C LCD  Buzzer
                          |
                         Wi-Fi
                          |
                          v
                 Google Apps Script
                          |
                          v
                  Google Spreadsheet
```

The ESP8266 is the controller. The RC522 communicates with it using SPI. The LCD uses I2C. The buzzer is driven by a suitable GPIO circuit. The ESP8266 communicates with Apps Script over Wi-Fi using HTTP(S).

## Planned workflow

1. Read the RFID UID.
2. Send the UID and requested operation to Apps Script.
3. Look up the UID in the Employee sheet.
4. If unknown, add the UID to New-User and return an unregistered-card response.
5. If registered, determine whether today's attendance row needs check-in or check-out.
6. Store the timestamp and calculate worked time when check-out is recorded.
7. Return a result to the ESP8266.
8. Display a clear LCD message and sound the buzzer according to the result.

## Attendance rules to finalize

Before implementation, the team must decide:
- What happens on a third scan on the same day?
- What happens if a user forgets to check out?
- Can a user check in again after checking out?
- How are overnight shifts handled, if relevant?
- What exact value is the required working duration?
- Does Demo Mode change the required duration, or only simulate elapsed time?
- When should a warning email be sent, and should it be sent immediately at check-out or later?

Do not silently invent these rules.

## Reliability principles

- Avoid duplicate attendance entries caused by repeated scans.
- Give the ESP8266 clear success/error responses from Apps Script.
- Handle Wi-Fi or server failures without displaying false success.
- Use server-side timestamps as the authoritative attendance time where practical.
- Validate UIDs and input values on the Apps Script side.
- Keep secrets and personal data out of Git.
