# Development Environment Setup

## Recommended starting environment

Use Arduino IDE 2 for the first version. It is beginner-friendly and supports the ESP8266 Arduino core and common libraries. This is a recommendation, not a restriction; the team can choose another environment later.

## Step 1 — Install Arduino IDE 2

Download it from the official Arduino software page:
https://www.arduino.cc/en/software

Official installation guide:
https://docs.arduino.cc/software/ide-v2/tutorials/getting-started/ide-v2-downloading-and-installing

## Step 2 — Add ESP8266 board support

The official ESP8266 Arduino core installation guide documents the Boards Manager method:
https://github.com/esp8266/Arduino/blob/master/doc/installing.rst

In Arduino IDE:
1. Open Preferences.
2. Find Additional Boards Manager URLs.
3. Add this ESP8266 package index URL:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

4. Open Boards Manager.
5. Search for **esp8266**.
6. Install the ESP8266 platform package.
7. Select the exact board model under Tools > Board after identifying the board.

Do not guess the board variant. Ask the team for a photo if the model is unknown.

## Step 3 — Connect the board

1. Connect the ESP8266 using the USB printer cable.
2. Check Tools > Port for a newly detected serial port.
3. If no port appears, the board may require a USB-to-serial driver. First identify the USB bridge chip (often CH340 or CP210x) from the board markings before installing a driver.
4. Select the board and port.
5. Upload a simple blink or Serial test before connecting other hardware.

## Step 4 — Libraries

Install only the libraries needed for the next isolated test. Likely library families include:
- MFRC522 RFID reader library
- LiquidCrystal_I2C LCD library

There are multiple libraries with similar names and APIs. Select and record the exact library name, author and version once the code is prepared. Do not install several competing libraries blindly.

## First milestone

The first milestone is not attendance. It is a reliable compile and upload of a minimal ESP8266 sketch, followed by readable Serial Monitor output.
