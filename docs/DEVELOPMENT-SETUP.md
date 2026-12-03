# Development Setup

The easiest route for this school project is **Arduino IDE 2**.

Start with [INSTALLATION-AND-FIRST-TEST.md](INSTALLATION-AND-FIRST-TEST.md), which walks through the IDE installation, ESP8266 board package, libraries, USB port and first sketch.

For physical wiring, follow [BREADBOARD-SETUP.md](BREADBOARD-SETUP.md) before inserting any jumper wires.

## Board profile

The supplied clear reference photo matches a NodeMCU-style ESP8266 board. Select:

**Tools → Board → esp8266 → NodeMCU 1.0 (ESP-12E Module)**

The D0–D8 labels printed on the board are mapped to ESP8266 GPIO numbers by the board package. Do not replace D-pin names with GPIO numbers casually.

## Board package URL

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

Official board setup:
https://github.com/esp8266/Arduino

## Required libraries

- MFRC522 — https://github.com/miguelbalboa/rfid
- LiquidCrystal I2C — Frank de Brabander version with `LiquidCrystal_I2C.h` and `lcd.init()`
- ArduinoJson 7.x — https://arduinojson.org/v7/

Do not install competing LCD libraries. If Library Manager shows several similarly named packages, use the installation guide and report any mismatch.

## First upload

Open `firmware/esp8266/tests/01_ESP8266_Serial_Test/` and upload the Serial test with no external modules connected. Open Serial Monitor at 115200 baud.

The board reference uses micro-USB. Confirm your cable end fits the board; a square USB-B printer connector does not fit a micro-USB socket.

If the COM port is missing, identify whether the USB-to-serial chip is CP2102 or CH340 before installing its official driver.

## Firmware configuration

Copy `firmware/esp8266/RFID_Attendance/config.example.h` to `config.h` in the same folder. Enter Wi-Fi and Apps Script settings there. The local `config.h` is ignored by Git and must never be committed.

## Backend

Follow [the Apps Script deployment guide](../backend/apps-script/README.md). Use synthetic data until the full system has passed testing.
