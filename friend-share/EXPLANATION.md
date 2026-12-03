# Friend Share — RFID Attendance System

This folder contains the project source code only, plus this short explanation.

## What's inside

- `esp8266/RFID_Attendance.ino` — main ESP8266 attendance firmware.
- `esp8266/config.example.h` — safe configuration template. Copy it as `config.h` locally and enter your own Wi-Fi details, Apps Script URL and API key.
- `esp8266/tests/` — five small sketches to test the ESP8266, I2C LCD, RC522 and buzzer separately.
- `apps-script/Code.gs` — Google Apps Script backend.
- `apps-script/appsscript.json` — Apps Script project manifest.

## Basic setup

1. Use Arduino IDE 2 and select **NodeMCU 1.0 (ESP-12E Module)** for the matching NodeMCU-style ESP8266 board.
2. Install the MFRC522, LiquidCrystal I2C (Frank de Brabander) and ArduinoJson 7.x libraries.
3. Run the diagnostic sketches one at a time, starting with the Serial test.
4. Copy `config.example.h` to `config.h` beside the main sketch. Add local Wi-Fi and Apps Script values. Never share or commit `config.h`.
5. Set up and deploy the Apps Script using `Code.gs` and `appsscript.json`.

## Wiring and safety

The complete pin-by-pin wiring guide is here:
https://github.com/notdevmyon/RFID/blob/main/docs/COMPLETE-WIRING-GUIDE.md

Important: the RC522 uses 3.3V only. Never apply 5V to ESP8266 GPIO. Confirm the LCD backpack's supply and I2C pull-up voltage before connecting it. Confirm the buzzer type/current before connecting it directly to a GPIO. If a module label or voltage is unclear, stop and ask instead of guessing.

## Project status

This is a source-code handoff copy. The firmware and backend still need to be compiled, deployed and tested on the actual hardware. Do not describe untested features as verified.

The files here are a snapshot of the main project at the time this folder was created. For later fixes, use the latest code in the main project folders or ask the project owner for an updated handoff.
