# Hardware Connections

**Status: Provisional pin plan only. The team's physical board and modules have not been inspected, so do not treat this as a confirmed wiring diagram.**

The integrated sketch currently defaults to a NodeMCU/Wemos-style ESP8266 pin map. If the actual board uses a different layout, update the pin definitions in `firmware/esp8266/RFID_Attendance/config.example.h` and the diagnostic sketches before wiring.

## Provisional NodeMCU-style pin map

| ESP8266 board label | GPIO | Module pin | Component |
|---|---:|---|---|
| D8 | 15 | SDA / SS | RC522 |
| D0 | 16 | RST | RC522 |
| D5 | 14 | SCK | RC522 |
| D6 | 12 | MISO | RC522 |
| D7 | 13 | MOSI | RC522 |
| D2 | 4 | SDA | I2C LCD |
| D1 | 5 | SCL | I2C LCD |
| D4 | 2 | Signal | Buzzer |

RC522 IRQ is not used. The RC522 pin labelled SDA is its SPI chip-select/SS pin in this wiring, not the LCD's I2C SDA line.

## Electrical rules

- ESP8266 GPIO uses 3.3V logic. Do not apply 5V to ESP8266 GPIO pins.
- MFRC522 modules should be powered from 3.3V. Never connect RC522 VCC to 5V.
- Connect grounds together where modules are powered from the same board.
- GPIO15/D8 is a boot-strap pin and must remain LOW during boot; if the connected reader/module interferes with booting, stop and report it before trying alternate wiring.
- GPIO16/D0 is used as the RC522 reset output in the current default map.
- GPIO2/D4 is a boot-strap pin and must be HIGH during boot. Do not use a buzzer or wiring arrangement that pulls it LOW during reset.
- The buzzer default is a GPIO tone output. Confirm the buzzer type and current rating. Do not connect a high-current buzzer directly to a GPIO.
- The LCD backpack's VCC and SDA/SCL pull-up voltage must be checked. Some backpacks pull I2C lines up to 5V, which must not be allowed to reach ESP8266 GPIO. Do not assume VIN/5V is safe for the signal pins.
- Disconnect USB power before changing breadboard wiring.

## Interfaces

- RC522 ↔ ESP8266: SPI (SCK, MOSI, MISO, SS, RST).
- I2C LCD ↔ ESP8266: I2C (SDA, SCL).
- Buzzer ↔ ESP8266: one suitable GPIO and ground.

## Before final wiring

1. Photograph the top of the ESP8266 board so its model and pin labels are readable.
2. Photograph the front and back of the RC522 module.
3. Photograph the LCD backpack and its labels.
4. Photograph the buzzer and any printed rating/markings.
5. Confirm whether the LCD is 16x2 or 20x4 and use the I2C scanner to find its address.
6. Confirm which board model is selected in Arduino IDE.

## Test order

1. ESP8266 USB/Serial test with no external modules.
2. LCD I2C scan and display test.
3. RC522 UID read test.
4. Buzzer test.
5. Integrated firmware test.

Do not mark a connection as verified until the team has physically tested it.
