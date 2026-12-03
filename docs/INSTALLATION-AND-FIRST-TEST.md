# Easy Setup Guide — RFID Attendance Hub

Follow this in order. First get the ESP8266 talking to your laptop, then test the reader and display, then connect Google Sheets.

## What the reference board appears to be

The provided clear board photo matches a NodeMCU-style ESP8266 with an ESP-12E/ESP-12F family module and a micro-USB socket. Select **NodeMCU 1.0 (ESP-12E Module)** in Arduino IDE.

Some board versions use CP2102 and some use CH340 USB-to-serial chips. The clear Quartz reference appears to show CP2102. If Windows does not show a COM port, identify the chip on your actual board before installing its driver.

The board uses micro-USB in the reference photo. A square-ended USB-B printer cable will not fit. Check the actual cable plug; never force it.

## Part A — Install Arduino IDE

1. Download Arduino IDE 2 from https://www.arduino.cc/en/software
2. Install it using the normal Windows installer.
3. Open Arduino IDE.
4. Go to **File → Preferences**.
5. Find **Additional boards manager URLs**.
6. Paste this URL:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

7. Press OK.
8. Open **Tools → Board → Boards Manager**.
9. Search for `esp8266`.
10. Install **esp8266 by ESP8266 Community**.
11. Open **Tools → Board → esp8266**.
12. Select **NodeMCU 1.0 (ESP-12E Module)**.

Official instructions: https://github.com/esp8266/Arduino

## Part B — Install the three libraries

In Arduino IDE open **Sketch → Include Library → Manage Libraries**.

Search and install:

1. **MFRC522** — the library maintained at https://github.com/miguelbalboa/rfid
2. **LiquidCrystal I2C** — choose the Frank de Brabander library version that provides `LiquidCrystal_I2C.h` and `lcd.init()`.
3. **ArduinoJson** — install version 7.x. The firmware uses the ArduinoJson 7 `JsonDocument` API. Guide: https://arduinojson.org/v7/

Do not install multiple different libraries with the same LCD name. If the compile error mentions `LiquidCrystal_I2C.h` or `lcd.init()`, send the exact error before changing libraries.

## Part C — Connect the board to Windows

1. Leave the RFID reader, LCD and buzzer disconnected.
2. Connect the correct USB cable to the NodeMCU micro-USB port and your laptop.
3. In Arduino IDE open **Tools → Port**.
4. Select the new COM port.
5. If no new port appears, open Windows Device Manager → Ports (COM & LPT) and check the USB device name.
6. If it says CP210x, use the official Silicon Labs VCP driver: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
7. If it says CH340, identify the exact chip and use its manufacturer's driver. Do not install random driver packs.

## Part D — Upload the first test

1. Open this sketch folder: `firmware/esp8266/tests/01_ESP8266_Serial_Test/`.
2. Open `01_ESP8266_Serial_Test.ino`.
3. Confirm the board is **NodeMCU 1.0 (ESP-12E Module)**.
4. Select the correct COM port.
5. Click Verify (the tick) to compile.
6. Click Upload (the arrow).
7. Open **Tools → Serial Monitor**.
8. Set baud rate to **115200**.
9. You should see `ESP8266 SERIAL TEST`, a chip ID and `ESP8266 is running.`

If this fails, stop here and send a screenshot of the first red compiler error or the upload/COM-port error.

## Part E — Test each component

Run one sketch at a time, following this order:

| Order | Sketch folder | Expected result |
|---:|---|---|
| 1 | `tests/01_ESP8266_Serial_Test` | Serial messages appear |
| 2 | `tests/02_I2C_Scanner` | LCD backpack I2C address appears |
| 3 | `tests/03_LCD_Test` | LCD displays ATTENDANCE HUB |
| 4 | `tests/04_RC522_UID_Test` | Card UID prints in Serial Monitor |
| 5 | `tests/05_Buzzer_Test` | Two short tones are heard |

Follow `docs/BREADBOARD-SETUP.md` before connecting the modules. The LCD voltage and buzzer type must be identified first.

## Part F — Configure the full attendance firmware

1. Open `firmware/esp8266/RFID_Attendance/`.
2. Copy `config.example.h`.
3. Rename the copy to `config.h`.
4. Open `config.h` and enter:
   - School Wi-Fi name.
   - School Wi-Fi password.
   - Deployed Apps Script URL ending in `/exec`.
   - The same API key stored in Apps Script Script Properties.
5. Save the file.
6. Open `RFID_Attendance.ino` in Arduino IDE.
7. Verify/compile it first. Only upload after the individual hardware tests pass.

The `config.h` file is excluded from Git. Do not upload it to GitHub or share it in a screenshot.

## Part G — Set up Google Sheets

Follow the full guide in `backend/apps-script/README.md`.

In brief:
1. Create a blank Google Spreadsheet.
2. Create an Apps Script project and paste `backend/apps-script/Code.gs`.
3. Add Script Properties named `SPREADSHEET_ID` and `API_KEY`.
4. Run `setupProjectSheets` once and approve permissions.
5. Add a synthetic test person in Employee.
6. Deploy as a Web App and copy the URL ending in `/exec`.
7. Place that URL and matching API key in the local `config.h`.

Keep email warnings disabled until the full test succeeds. Use fake names, test UIDs and test email addresses during development.

## What to send after a test

Send:
- The sketch name.
- Board name selected in Arduino IDE.
- The first red compiler error, if any.
- Upload output, if upload fails.
- Serial Monitor output.
- A clear photo of the wiring if a hardware test fails.

Please don't send only “not working”; the first error line is the useful clue.
