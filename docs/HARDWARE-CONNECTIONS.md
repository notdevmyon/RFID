# Hardware Connections

## Board identification

The clearest supplied reference photo shows a **NodeMCU-style ESP8266 development board**, using an ESP-12E/ESP-12F family Wi-Fi module. It has two rows of header pins, D0–D8 labels, RX/TX, 3V3, GND, VIN, RST/FLASH buttons and a micro-USB connector.

The Quartz Components reference photo appears to show a CP2102 USB-to-serial bridge. Other NodeMCU clones may use CH340, so check the exact chip on the board you receive. The first two supplied image URLs could not be opened by the image viewer; the clear third photo is the basis for this board identification.

Use **NodeMCU 1.0 (ESP-12E Module)** in Arduino IDE if your physical board has the same NodeMCU-style pin labels.

References:
- [NodeMCU ESP8266 board documentation](https://arduino-esp8266.readthedocs.io/en/latest/boards.html)
- [ESP8266 boot-mode requirements](https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html)

## NodeMCU pin mapping

| Board label | ESP8266 GPIO | Function |
|---|---:|---|
| D0 | GPIO16 | General digital I/O |
| D1 | GPIO5 | General digital I/O / I2C SCL in this project |
| D2 | GPIO4 | General digital I/O / I2C SDA in this project |
| D3 | GPIO0 | Boot-strap pin |
| D4 | GPIO2 | Boot-strap pin; may also drive onboard LED |
| D5 | GPIO14 | SPI SCK |
| D6 | GPIO12 | SPI MISO |
| D7 | GPIO13 | SPI MOSI |
| D8 | GPIO15 | SPI SS / boot-strap pin |
| RX | GPIO3 | UART receive |
| TX | GPIO1 | UART transmit |
| 3V3 | — | Regulated 3.3V output |
| GND | — | Ground |
| VIN / VU | — | USB/external supply rail depending on board revision; not for RC522 |

## Project pin plan

| Component pin | NodeMCU pin | GPIO |
|---|---|---:|
| RC522 SDA / SS | D8 | 15 |
| RC522 SCK | D5 | 14 |
| RC522 MOSI | D7 | 13 |
| RC522 MISO | D6 | 12 |
| RC522 RST | D0 | 16 |
| RC522 VCC | 3V3 | — |
| RC522 GND | GND | — |
| LCD SDA | D2 | 4 |
| LCD SCL | D1 | 5 |
| LCD GND | GND | — |
| Buzzer signal | D4 | 2 |
| Buzzer GND | GND | — |

The RC522 pin marked SDA is being used as SPI chip-select (SS), not as I2C SDA. Leave the RC522 IRQ pin unconnected.

The current integrated firmware and diagnostic sketches use this pin plan. If the physical board has different labels, stop and confirm before changing the configuration.

## Important electrical checks

- ESP8266 GPIO signals are 3.3V logic. Never apply 5V to a GPIO.
- The RC522 must be powered from 3V3. Never connect its VCC to VIN, VU or 5V.
- GPIO15/D8 must be LOW at startup for normal flash boot.
- GPIO0/D3 and GPIO2/D4 must be HIGH at startup. Avoid external wiring that forces them LOW while powering up.
- D4/GPIO2 can also be connected to an onboard LED on some NodeMCU boards.
- The current buzzer output is D4. Confirm that the buzzer is a suitable low-current piezo buzzer and does not pull this pin LOW at startup.
- The LCD I2C backpack's VCC and SDA/SCL pull-up voltage must be identified before it is connected. Many backpacks pull the I2C lines up to their supply voltage. ESP8266 GPIO must not receive 5V.
- The team has not listed a logic-level shifter. Do not improvise a 5V LCD connection.
- Connect all module grounds to the same GND reference.
- Disconnect USB power before changing any jumper wires.

## Breadboard layout

Read [BREADBOARD-SETUP.md](BREADBOARD-SETUP.md) before wiring. It explains the connected five-hole groups, centre gap, power rails, the small-board placement and the staged connection order.

## Current wiring status

The NodeMCU-style board profile is identified from the reference photo, but the physical board and modules have not yet been tested together.

The RC522 signal pin plan is documented. The LCD supply/pull-up voltage and buzzer type still need confirmation before those parts are powered.

## Test sequence

1. ESP8266 USB/Serial test with no modules connected.
2. RC522 UID test, using 3.3V power.
3. LCD I2C scan and display test after voltage checks.
4. Buzzer test after type/current check.
5. Integrated firmware test after individual tests pass.

Do not mark a connection as verified until the team confirms it on the physical setup.
