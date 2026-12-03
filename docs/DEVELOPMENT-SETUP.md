# Development Environment Setup

## Recommended starting environment

Use **Arduino IDE 2** for the first version. It is suitable for compiling and uploading sketches to the ESP8266 and avoids adding PlatformIO complexity while the team is learning.

Download: https://www.arduino.cc/en/software

Official start guide: https://docs.arduino.cc/software/ide-v2/tutorials/getting-started/ide-v2-downloading-and-installing

## Step 1 — Install ESP8266 board support

The ESP8266 Arduino core's official instructions are here:
https://github.com/esp8266/Arduino

In Arduino IDE:
1. Open Preferences.
2. Find Additional Boards Manager URLs.
3. Add:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

4. Open Boards Manager.
5. Search for **esp8266**.
6. Install the ESP8266 platform. The official repository currently marks core **3.1.2** as its latest release; use that stable release unless a later stable version is shown in Boards Manager.
7. Select the exact board model under Tools > Board. The code's default pin labels assume NodeMCU/Wemos-style D-pin labels; do not select a board at random.

## Step 2 — Install the libraries

Use Library Manager to install:
- **MFRC522** — for the RC522 RFID reader. The library documentation lists ESP8266 compatibility: https://github.com/MajenkoLibraries/MFRC522
- **LiquidCrystal I2C** — select a version that provides `LiquidCrystal_I2C.h` and the `lcd.init()` method.
- **ArduinoJson** — version 7.x for request/response JSON.

The ESP8266 platform itself provides Wi-Fi, SPI, I2C, HTTPS client and HTTP client support.

## Step 3 — Open the diagnostic sketches

Each test sketch is in its own folder. Open the matching `.ino` file.

1. `firmware/esp8266/tests/01_ESP8266_Serial_Test/`
2. `firmware/esp8266/tests/02_I2C_Scanner/`
3. `firmware/esp8266/tests/03_LCD_Test/`
4. `firmware/esp8266/tests/04_RC522_UID_Test/`
5. `firmware/esp8266/tests/05_Buzzer_Test/`

Run the serial test first, before connecting the other components.

## Step 4 — Configure integrated firmware

1. Open `firmware/esp8266/RFID_Attendance/RFID_Attendance.ino`.
2. In the same folder, make a copy of `config.example.h` named `config.h`.
3. Fill in the school's Wi-Fi name/password, the Apps Script deployment URL and the shared API key.
4. Do not commit `config.h`. The folder's `.gitignore` excludes it.
5. Select the correct board and port, then compile.

The Wi-Fi and API values are placeholders until the Apps Script deployment is created.

## Step 5 — USB connection

1. Connect the ESP8266 using the USB printer cable.
2. Check Tools > Port for a newly detected serial port.
3. If no port appears, identify the USB-to-serial chip printed on the board (often CH340 or CP210x) before installing a matching driver.
4. Select the detected port.
5. Upload the serial test sketch.
6. Open Serial Monitor at **115200 baud**.

## Tomorrow's first hardware session

- Begin with the board only and the serial test.
- Record board model, selected IDE board, port and exact upload result.
- Then run the I2C scanner after connecting the LCD safely.
- Test the RC522 separately and record the version register and UID output.
- Test the buzzer separately.
- Only integrate after the individual tests work.

## Important

Do not connect all modules at once during first-time diagnosis. Do not power the RC522 from 5V. The LCD backpack's supply and I2C pull-up voltage must be checked before connection to ESP8266 GPIO. The final wiring still depends on photos/model markings from the actual modules.
