# Hardware Connections

**Status: Planning only. No pin connection in this document is confirmed against the team's physical boards yet.**

The team has an ESP8266 board, MFRC522 reader, I2C LCD, buzzer, breadboard, jumper wires and USB printer cable. The exact ESP8266 variant and module pin labels must be identified before final wiring.

## Important electrical rules

- ESP8266 GPIO is 3.3V logic. Do not apply 5V to its GPIO pins.
- MFRC522 modules are intended for 3.3V operation. Power the reader from a suitable 3.3V supply, not 5V.
- Connect all module grounds to a common ground.
- Do not assume every pin labelled D0/D1/etc. is the same as its GPIO number. Board labels and GPIO numbers differ.
- Check the LCD backpack's supply and I2C signal-voltage requirements before connecting it. Some I2C backpacks pull SDA/SCL up to their supply voltage; do not allow 5V pull-ups to reach ESP8266 GPIO.
- Do not connect a buzzer that draws more current than a GPIO can safely provide. Identify the buzzer type and rating first.
- Disconnect USB power before changing breadboard wiring.

## Interfaces

- RC522 ↔ ESP8266: SPI (SCK, MOSI, MISO, SS/SDA, RST) plus power and ground.
- I2C LCD ↔ ESP8266: SDA and SCL plus power and ground.
- Buzzer ↔ ESP8266: a suitable GPIO and ground, subject to the buzzer's electrical rating.

## Before wiring

1. Take a clear photo of the top of the ESP8266 board so its model and pin labels are readable.
2. Take clear photos of the RC522, LCD backpack and buzzer labels.
3. Confirm whether the LCD is a 16x2 or 20x4 unit and note its backpack markings.
4. Confirm the buzzer is active or passive if known.
5. Only then create a pin-by-pin wiring table.

## Test order

1. ESP8266 USB connection and Serial output.
2. I2C scanner and LCD test.
3. RC522 UID reading test.
4. Buzzer test.
5. Combined hardware test.

Do not connect every component at once during initial debugging. Isolate faults one component at a time.
