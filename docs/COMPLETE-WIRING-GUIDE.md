# Complete Wiring Guide — NodeMCU ESP8266 RFID Attendance Hub

**Purpose:** This is the single source of truth for connecting every listed hardware part. It is written for the student, teammate, school lab helper and any AI assistant helping with setup.

**Target board:** NodeMCU-style ESP8266 development board with ESP-12E/ESP-12F family module, based on the supplied reference image. The real board revision must still be checked against its printed labels.

**Project hardware only:** ESP8266 NodeMCU board, RC522/MFRC522 reader, RFID cards, I2C LCD, buzzer, breadboard, jumper wires and the available USB cable. Do not add, replace or assume extra hardware without the student's approval.

---

## 0. Rules before touching wires

1. Disconnect the USB cable before adding, removing or moving jumper wires.
2. The ESP8266 GPIO signals are **3.3V logic**. Never apply 5V to a GPIO.
3. The RC522 reader must be powered from **3V3**, never VIN, VU or 5V.
4. All connected modules must share a common GND.
5. Never connect 3V3 directly to GND.
6. Never force the NodeMCU pins into the breadboard. If the small breadboard does not fit the board cleanly, place the NodeMCU beside the breadboard and use jumper wires.
7. Do not assume the breadboard side rails are connected all the way along. Some rails are split; some mini breadboards have no rails.
8. Do not connect the LCD power until its backpack voltage and I2C pull-up arrangement are confirmed.
9. Do not connect an unknown buzzer directly to an ESP8266 GPIO. Confirm whether it is a small passive piezo buzzer and check its rating first.
10. If the physical board labels or module labels differ from this guide, **STOP** and ask for a photo. Do not let an AI guess a pin.

## 1. Identify the NodeMCU board

The clear supplied reference photo matches a NodeMCU-style ESP8266 board with:
- ESP-12E/ESP-12F family metal-shielded Wi-Fi module.
- Two rows of header pins labelled D0–D8, RX, TX, 3V3, GND and VIN.
- RST and FLASH buttons.
- Micro-USB connector.
- A USB-to-serial bridge; CP2102 appears in the clear reference, but some board revisions use CH340.

For a matching board, choose this Arduino IDE profile:

**Tools → Board → esp8266 → NodeMCU 1.0 (ESP-12E Module)**

The actual USB bridge chip may differ from the reference image. If Windows does not show a COM port, read the USB chip marking on the real board before selecting a driver.

The board pictured has micro-USB. Check that the cable plug fits. A square USB-B printer connector does not fit a micro-USB socket. Never force it.

Official NodeMCU/ESP8266 board references:
- https://arduino-esp8266.readthedocs.io/en/latest/boards.html
- https://github.com/esp8266/Arduino/blob/master/doc/boards.rst

## 2. NodeMCU pin name conversion

The D labels printed on the board are aliases. They are not the raw GPIO numbers.

| Printed label | ESP8266 GPIO | Planned use |
|---|---:|---|
| D0 | GPIO16 | RC522 RST |
| D1 | GPIO5 | LCD SCL |
| D2 | GPIO4 | LCD SDA |
| D3 | GPIO0 | Unused |
| D4 | GPIO2 | Buzzer signal, only after checking buzzer |
| D5 | GPIO14 | RC522 SCK |
| D6 | GPIO12 | RC522 MISO |
| D7 | GPIO13 | RC522 MOSI |
| D8 | GPIO15 | RC522 SDA/SS |
| RX | GPIO3 | USB serial receive; leave free |
| TX | GPIO1 | USB serial transmit; leave free |
| 3V3 | — | Regulated 3.3V output |
| GND | — | Common ground |
| VIN / VU | — | Do not use for RC522 |

Do not use ESP8266 GPIO6–GPIO11 as ordinary project pins; they are normally connected to flash memory on ESP-12 modules.

Reference: https://arduino-esp8266.readthedocs.io/en/latest/boards.html

## 3. Master connection table

This is the planned wiring for the current firmware. It is not a claim that the real modules have already been tested.

| Part | Module pin / lead | NodeMCU connection | Status |
|---|---|---|---|
| RC522 | SDA / SS | D8 (GPIO15) | Planned |
| RC522 | SCK | D5 (GPIO14) | Planned |
| RC522 | MOSI | D7 (GPIO13) | Planned |
| RC522 | MISO | D6 (GPIO12) | Planned |
| RC522 | RST | D0 (GPIO16) | Planned |
| RC522 | VCC / 3.3V | 3V3 | Required supply |
| RC522 | GND | GND | Required |
| RC522 | IRQ | Leave unconnected | Not used |
| I2C LCD | SDA | D2 (GPIO4) | Planned, after voltage check |
| I2C LCD | SCL | D1 (GPIO5) | Planned, after voltage check |
| I2C LCD | GND | GND | Required |
| I2C LCD | VCC | STOP until module is identified | Voltage not confirmed |
| Buzzer | Signal / + | D4 (GPIO2) | Conditional |
| Buzzer | GND / - | GND | Conditional |
| RFID card | No wires | Tap near RC522 antenna | Wireless card |
| USB cable | USB connector | NodeMCU USB socket ↔ computer | Board power/programming |

The RC522 breakout's pin labelled **SDA** is used as SPI chip-select (**SS**) in this project. It is not the LCD's I2C SDA. The RC522 IRQ pin is not needed.

The MFRC522 chip supports SPI and operates from a low-voltage supply. The module breakout should be powered from 3.3V. Do not treat the RC522 signal pin names as the LCD's I2C bus.
- NXP MFRC522 datasheet: https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf

## 4. Breadboard placement and common ground

A solderless breadboard is a temporary connection board.

- On a typical terminal strip, each group of five holes in one numbered row is internally connected.
- The centre trench separates the two terminal groups.
- Power rails, when provided, usually run along the sides. Some rails are split in the middle.
- Some mini breadboards have no continuous power rails.

Do not assume the connectivity from colours alone. Follow the breadboard's printed markings or use a continuity meter if one is available.

### How to place the parts

1. Keep the NodeMCU beside the breadboard if the board is too wide or blocks useful holes.
2. If it fits across the breadboard centre trench without force, it may straddle the trench with one pin row on each side.
3. Place the RC522 so its pins are accessible. It does not need to sit directly on the NodeMCU.
4. Use jumper wires to connect one labelled module pin at a time.
5. Keep power and signal wires visually separate where practical.
6. Do not put two different signals in the same internally connected five-hole row.

### Power and GND distribution

For the first test, power the NodeMCU by USB only.

- Connect NodeMCU GND to one breadboard ground row/rail if the breadboard provides a verified continuous row.
- Connect RC522 GND to that same ground row/rail.
- Connect NodeMCU 3V3 to the RC522 VCC only.
- If using a side rail, verify that it is continuous. If split, do not bridge it unless you have confirmed the two halves are intended to be joined.
- Do not connect the red/positive rail to the blue/ground rail.
- Do not distribute VIN/5V to the RC522.

A small breadboard may not have enough space for every module. Keep the NodeMCU outside it and use jumper wires rather than forcing the layout.

## 5. RC522 — exact wire-by-wire setup

**This module is the first peripheral to test.**

Disconnect USB, then connect:

| RC522 marking | Wire goes to |
|---|---|
| SDA / SS | NodeMCU D8 |
| SCK | NodeMCU D5 |
| MOSI | NodeMCU D7 |
| MISO | NodeMCU D6 |
| RST | NodeMCU D0 |
| 3.3V / VCC | NodeMCU 3V3 |
| GND | NodeMCU GND |
| IRQ | Nothing |

### RC522 warnings

- VCC is 3.3V only. Never use VIN or 5V.
- The RC522 module and NodeMCU must share GND.
- The D8/GPIO15 line is also an ESP8266 boot strap pin. GPIO15 must be LOW during normal flash startup. If connecting RC522 causes the NodeMCU not to boot, disconnect USB, remove the RC522 SDA/SS wire and retry the board-only serial test. Report the result; do not randomly rearrange pins.
- Do not connect RC522's SDA/SS to D2. D2 is reserved for the LCD's I2C SDA.
- Place the RFID card over the RC522 antenna area; the card does not get wired.

### RC522 test

Open `firmware/esp8266/tests/04_RC522_UID_Test/04_RC522_UID_Test.ino`.

Expected:
- Serial Monitor at 115200 baud shows a non-zero/non-FF RC522 version register.
- When a card is tapped, a hexadecimal UID appears.

If the version is 0x00 or 0xFF, stop and inspect 3.3V, GND, SS, SCK, MOSI, MISO and RST.

## 6. I2C LCD — exact signal wires, power held pending

Planned signal wires:

| LCD backpack marking | NodeMCU connection |
|---|---|
| SDA | D2 |
| SCL | D1 |
| GND | GND |
| VCC | Do not connect until voltage/pull-ups are confirmed |

### Why LCD VCC is on hold

The common LCD backpack uses a PCF8574/PCF8574A I2C expander. These chips can run across a wide supply range, but the I2C bus pull-up voltage depends on the circuit and its supply. Many LCD backpacks are designed for 5V and pull SDA/SCL up to 5V.

ESP8266 GPIO is not 5V tolerant. Therefore:
- Do not power an unknown LCD backpack from 5V and connect its SDA/SCL directly to ESP8266.
- Do not assume the backpack is safe just because its connector says SDA and SCL.
- Do not connect VCC to 3V3 unless the complete LCD/backpack module is confirmed to operate correctly at 3.3V.
- The team's listed hardware does not include a level shifter, so do not improvise an unapproved 5V interface.

Send a sharp photo of the LCD's front, rear backpack, IC marking and any printed voltage labels before deciding its VCC connection.

Datasheet background:
- NXP PCF8574: https://www.nxp.com/docs/en/data-sheet/PCF8574_PCF8574A.pdf
- TI PCF8574: https://www.ti.com/lit/ds/symlink/pcf8574.pdf

### LCD test after the power interface is confirmed

1. Connect LCD GND to NodeMCU GND.
2. Connect SDA to D2 and SCL to D1.
3. Connect VCC only according to the confirmed LCD/backpack electrical rating.
4. Upload `02_I2C_Scanner`.
5. Note the detected address, often 0x27 or 0x3F.
6. Set `LCD_I2C_ADDRESS` in local `config.h`.
7. Upload `03_LCD_Test`.

If no address appears, check the supply, common ground, SDA and SCL. Do not increase voltage as a random fix.

## 7. Buzzer — conditional connection

The current firmware and test sketch use the Arduino `tone()` function. This assumes a small passive piezo buzzer that can be driven safely by the selected GPIO.

Planned connection only after confirming the buzzer:

| Buzzer marking | NodeMCU connection |
|---|---|
| + / Signal | D4 (GPIO2) |
| - / GND | GND |

For a bare passive piezo element, follow its markings if present. For a buzzer module, check its voltage/current rating and input type first.

### Buzzer warnings

- Do not connect an unknown high-current buzzer directly to a GPIO.
- Do not assume an active buzzer behaves like a passive piezo.
- D4/GPIO2 is a boot-strap pin and must be HIGH during startup. Some ESP8266 boards also connect an onboard LED to GPIO2. If the external buzzer holds D4 LOW during boot, the board may fail to start.
- If the buzzer's type or rating is unknown, leave it disconnected and continue other independent tests.

Run `05_Buzzer_Test` only after the buzzer is identified as safe for the direct GPIO test.

## 8. USB cable and computer connection

The reference board has a micro-USB port.

1. Confirm that the cable's board end is micro-USB and fits without force.
2. Start with no external modules connected.
3. Connect NodeMCU to the school computer.
4. Open Arduino IDE and select **NodeMCU 1.0 (ESP-12E Module)**.
5. Select the COM port that appears.
6. Upload the serial test.
7. Set Serial Monitor to 115200 baud.

The USB cable supplies the board and carries serial/programming data. It is not connected to the RC522 or LCD pins.

If no COM port appears, read the USB bridge chip marking. CP2102 and CH340 are common variants; install a driver only after identifying the actual chip.

## 9. Exact safe build order

Do not connect every module at the same time.

### Stage 1 — NodeMCU only
- No RC522, LCD or buzzer connected.
- Upload the Serial test.
- Confirm chip ID and repeating status text.

### Stage 2 — RC522 only
- Disconnect USB.
- Wire RC522 using section 5.
- Reconnect USB and run the RC522 UID test.
- Confirm version register and card UID.
- If boot fails, disconnect reader and troubleshoot D8/SS.

### Stage 3 — LCD
- First identify the LCD backpack and its voltage/pull-ups.
- Connect only when safe for ESP8266 3.3V logic.
- Run I2C scan, then LCD test.

### Stage 4 — Buzzer
- Confirm passive/active type and voltage/current.
- Connect only if suitable for direct GPIO test.
- Run buzzer test.

### Stage 5 — Integrated attendance
- Connect only components that passed individual tests.
- Copy `config.example.h` to local `config.h`.
- Set school Wi-Fi, Apps Script URL and API key.
- Compile and upload `RFID_Attendance.ino`.
- Test with synthetic Employee data.

## 10. Troubleshooting quick table

| Symptom | First checks |
|---|---|
| No COM port | Cable fit, USB data cable, actual CP2102/CH340 chip and matching driver |
| Upload fails | Correct board/port, USB cable, board-only test, serial output |
| Board does not boot with RC522 | Disconnect USB; remove RC522 SDA/SS from D8; retry board-only |
| RC522 version is 0x00 or 0xFF | RC522 3.3V, GND, D8/SS, D5/SCK, D6/MISO, D7/MOSI, D0/RST |
| No UID | Card type/compatibility, antenna alignment, RC522 test output |
| I2C scanner finds nothing | LCD supply safety, common GND, SDA D2, SCL D1 |
| LCD is blank but scanner finds address | Correct address, contrast trimmer, display size, library |
| Board reboots when buzzer connected | Disconnect buzzer; verify type/current and D4 boot-level interaction |
| Full firmware reports network error | Wi-Fi credentials, network access, Apps Script deployment URL and redirect behaviour |

## 11. Instructions for another AI or school computer agent

Use this section as the setup contract:

1. Read this entire file before connecting anything.
2. Read `docs/INSTALLATION-AND-FIRST-TEST.md` and `firmware/esp8266/README.md`.
3. Preserve the existing pin plan unless the actual board/module labels prove it is incompatible.
4. Never apply 5V to ESP8266 GPIO.
5. Never power RC522 from VIN/5V; use 3V3.
6. Do not connect the LCD supply or its I2C lines until the backpack voltage and pull-up arrangement are known.
7. Do not connect the buzzer directly until type and current are confirmed.
8. Never infer breadboard rail continuity from rail colour.
9. Perform one stage at a time. Record PASS, FAIL or BLOCKED with evidence.
10. Do not mark any test PASS without a real compile/upload/serial/hardware result.
11. Do not install substitute components, change the project scope or rewrite working code without the student's approval.
12. If a critical label, voltage, pin or connector is unclear, stop and request a photo instead of guessing.
13. Do not expose Wi-Fi passwords, API keys, student information or real attendance records in screenshots or GitHub commits.

## 12. Hinglish quick explanation — catboy mode

Okay, ab wiring ka simple funda:

- **GND sabka common hota hai.** NodeMCU ka GND aur RC522 ka GND same ground point par connect karna.
- **RC522 ka VCC sirf 3V3.** VIN/5V bilkul nahi, warna module kharab ho sakta hai.
- **RC522 ke SDA ko D8 par lagana hai.** Yahan SDA ka matlab SPI ka SS/chip-select hai. LCD wala SDA alag hai.
- **LCD ka SDA D2 aur SCL D1 hai.** But pehle LCD ke back side ki photo se voltage confirm karenge. Direct 5V I2C ESP8266 ko damage kar sakta hai.
- **Buzzer D4 par tabhi** jab passive piezo aur safe current confirm ho. Unknown buzzer ko abhi side mein rakho.
- **Breadboard mein same five-hole row connected hoti hai.** Centre gap ke across connection nahi hota. Power rails split ho sakti hain.
- **Wire move karne se pehle USB nikaalo.** Pehle board-only, phir RC522, phir LCD, phir buzzer. Sab ek saath mat lagana.

Slow setup = fewer bugs. Catboy approved.

---

## 13. Test record

Use `testing/TEST-RESULTS.md` to record each stage.

For every test record:
- Actual NodeMCU board label/model.
- Arduino IDE board profile and COM port.
- Exact sketch name.
- Expected result.
- Actual result.
- First compile/upload/Serial error.
- Clear wiring photo if the test is blocked.
- PASS / FAIL / BLOCKED.

No result should be called verified until the student or teammate reports the physical test outcome.
