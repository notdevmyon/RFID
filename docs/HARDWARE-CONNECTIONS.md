# Hardware Connections

**Read first:** [COMPLETE-WIRING-GUIDE.md](COMPLETE-WIRING-GUIDE.md) is the master wiring reference. It contains every current connection, NodeMCU pin mapping, breadboard guidance, electrical cautions, staged build order, troubleshooting and instructions for other AI/school lab helpers.

## Current planned NodeMCU connections

| Component | Module pin | NodeMCU pin |
|---|---|---|
| RC522 | SDA / SS | D8 |
| RC522 | SCK | D5 |
| RC522 | MOSI | D7 |
| RC522 | MISO | D6 |
| RC522 | RST | D0 |
| RC522 | VCC | 3V3 only |
| RC522 | GND | GND |
| I2C LCD | SDA | D2, after voltage check |
| I2C LCD | SCL | D1, after voltage check |
| I2C LCD | VCC | STOP until backpack rating and pull-ups are confirmed |
| I2C LCD | GND | GND |
| Buzzer | Signal / + | D4, only after type/current check |
| Buzzer | GND / - | GND |

This plan assumes the NodeMCU-style D0–D8 labels shown in the supplied board reference. Confirm the real board labels before wiring.

## Non-negotiable safety points

- RC522 VCC is 3.3V only. Never VIN or 5V.
- ESP8266 GPIO uses 3.3V logic. Never apply 5V to a GPIO.
- GPIO15/D8, GPIO0/D3 and GPIO2/D4 are boot-strap pins. Startup levels matter.
- The LCD backpack may pull I2C lines up to its supply voltage. Do not connect it until its supply and pull-up arrangement are known.
- Do not connect an unknown/high-current buzzer directly to an ESP8266 GPIO.
- All connected modules share GND.
- Disconnect USB before moving wires.

## Build order

1. NodeMCU alone: upload Serial test.
2. RC522 alone: run UID test.
3. LCD: confirm voltage/pull-ups, run I2C scanner, then LCD test.
4. Buzzer: identify type/rating, then run buzzer test.
5. Integrated firmware only after each separate test passes.

The physical board and modules have not yet been tested. Do not mark any wiring PASS until a teammate confirms it.
