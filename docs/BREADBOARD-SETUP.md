# Catboy's Breadboard Guide — ESP8266 Attendance Hub

A tiny lab guide for wiring the NodeMCU, RC522, LCD and buzzer. Read first, connect second. No speedrunning electronics, please.

## 1. Identify the board

The supplied reference photos show a **NodeMCU-style ESP8266 development board** using an ESP-12E/ESP-12F family module. The clearest photo shows:
- Two rows of header pins labelled D0–D8, RX, TX, 3V3, GND and VIN.
- A micro-USB connector.
- RST and FLASH buttons.
- A USB-to-serial bridge. The exact bridge can vary by board revision; one reference image appears to show CP2102.

In Arduino IDE, the matching board profile is normally **NodeMCU 1.0 (ESP-12E Module)**. The board labels D0–D8 are not the same numbers as ESP8266 GPIO numbers.

Official pin mapping:
https://arduino-esp8266.readthedocs.io/en/latest/boards.html#nodemcu-1-0-esp-12e-module

## 2. Breadboard basics — breadboard ka scene

A breadboard is for temporary connections. You do not need to solder.

- On many small breadboards, each group of five holes in one numbered row is connected internally.
- The five holes on the other side of the centre gap are a separate group.
- The centre gap separates the left and right terminal areas.
- If your board has red and blue side rails, those rails usually run lengthwise. Some rails are split in the middle.
- Some mini breadboards have no long power rails at all.

Do not assume the inside connections from appearance alone. Use the printed markings or a multimeter continuity test if available.

### Tiny diagram — typical terminal strips

```text
Left side              Centre gap          Right side
A  B  C  D  E             ||             F  G  H  I  J
o--o--o--o--o              ||             o--o--o--o--o   Row 1
o--o--o--o--o              ||             o--o--o--o--o   Row 2

Each five-hole group is connected horizontally.
The centre gap keeps the two groups separate.
```

Your mini breadboard may look different. Check the exact model.

## 3. Safety rules — pehle safety, phir wiring

1. Unplug the USB cable before inserting, removing or moving jumper wires.
2. ESP8266 GPIO signals are 3.3V logic. Never feed 5V into a GPIO pin.
3. The RC522 reader must be powered from 3V3, not VIN or 5V.
4. Connect all grounds to a common GND.
5. Do not short 3V3 to GND.
6. Do not force the NodeMCU into a small breadboard. If it blocks holes or does not fit neatly, keep it beside the breadboard and use jumper wires from its header pins.
7. The reference board has a micro-USB socket. Check the cable connector: a square USB-B printer plug will not fit a micro-USB socket. Never force it.
8. The LCD backpack voltage is not yet confirmed. Do not connect its VCC, SDA or SCL until the backpack is identified.
9. The buzzer type and current rating are not yet confirmed. Do not connect an unknown high-current buzzer directly to a GPIO.

## 4. NodeMCU pin names

| Board label | ESP8266 GPIO | Typical use in this project |
|---|---:|---|
| D0 | GPIO16 | RC522 reset |
| D1 | GPIO5 | LCD SCL |
| D2 | GPIO4 | LCD SDA |
| D3 | GPIO0 | Unused |
| D4 | GPIO2 | Buzzer signal, only after buzzer type is confirmed |
| D5 | GPIO14 | RC522 SCK |
| D6 | GPIO12 | RC522 MISO |
| D7 | GPIO13 | RC522 MOSI |
| D8 | GPIO15 | RC522 SDA/SS |
| 3V3 | — | RC522 power |
| GND | — | Common ground |
| VIN / VU | — | Do not use for the RC522 |

## 5. RC522 connection plan

The RC522's pin labelled **SDA** is used as SPI chip-select (SS) in this setup. It is not the LCD's I2C SDA.

| RC522 pin | NodeMCU pin | GPIO |
|---|---|---:|
| SDA / SS | D8 | 15 |
| SCK | D5 | 14 |
| MOSI | D7 | 13 |
| MISO | D6 | 12 |
| RST | D0 | 16 |
| 3.3V / VCC | 3V3 | — |
| GND | GND | — |
| IRQ | Leave unconnected | — |

Do not connect RC522 VCC to VIN, VU or 5V.

### Boot-pin warning

ESP8266 checks GPIO15, GPIO0 and GPIO2 when it starts. GPIO15/D8 must be LOW for normal flash boot; GPIO0/D3 and GPIO2/D4 must be HIGH. The default RC522 chip-select connection uses D8 because it is a common ESP8266 SPI mapping. If the board fails to boot while the reader is connected, unplug USB, disconnect the RC522 SDA/SS lead, then retry the board-only Serial test. Do not randomly move the wires or change several pins at once.

References:
- https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html
- https://github.com/miguelbalboa/rfid

## 6. LCD connection plan — WAIT FOR VOLTAGE CHECK

The code's current default is:
- LCD SDA → D2
- LCD SCL → D1
- LCD GND → GND

The LCD's VCC is intentionally not assigned here yet.

Many I2C LCD backpacks are designed for 5V and may pull SDA/SCL up to their supply voltage. ESP8266 GPIO must not receive 5V. Before connecting the LCD, inspect the backpack markings and determine whether its I2C pull-ups are tied to 5V. The team has not listed a level shifter, so do not improvise or connect it blindly. Send a clear photo of the LCD's back for the next wiring decision.

## 7. Buzzer connection plan — WAIT FOR TYPE CHECK

The firmware uses `tone()`, which is intended for a passive piezo buzzer. The planned signal pin is D4/GPIO2 and GND is the return.

GPIO2/D4 must be HIGH while the ESP8266 boots. Confirm the buzzer type, polarity and current before connecting it. If it is an active buzzer module or its rating is unknown, leave it disconnected for the first tests.

## 8. Build the circuit in stages

### Stage A — board only

1. Keep all modules disconnected.
2. Put the NodeMCU beside the breadboard.
3. Connect the USB cable to the board and laptop only after confirming the connector fits.
4. Upload the Serial test.
5. Open Serial Monitor at 115200 baud.
6. Confirm the board prints its chip ID and “ESP8266 is running.”

### Stage B — RC522 only

1. Unplug USB.
2. Connect RC522 GND to NodeMCU GND.
3. Connect RC522 VCC to NodeMCU 3V3.
4. Connect the SPI and reset wires using the table above.
5. Check every connection before plugging USB back in.
6. Upload the RC522 UID test and scan a test card.
7. If the board does not boot, disconnect the reader and report the exact Serial boot message.

### Stage C — LCD

Do not do this stage until its voltage and I2C pull-up arrangement are confirmed. After that, connect SDA/SCL and run the I2C scanner before running the LCD test.

### Stage D — buzzer

Do not do this stage until the buzzer is identified as a suitable low-current piezo unit. Run the buzzer test by itself first.

### Stage E — integrated system

Only combine modules after their individual test sketches pass. Then configure the Wi-Fi and Apps Script values in the local `config.h`.

## 9. Catboy's quick checklist

- USB disconnected before wiring?
- NodeMCU pin labels checked?
- RC522 VCC connected to 3V3 only?
- All GND connections common?
- LCD voltage checked?
- Buzzer type checked?
- No loose wires touching adjacent pins?
- Test one module at a time?

Slow and clean wiring saves a lot of “why is nothing working” drama.

## 10. Catboy explains it in Hinglish

Okay, tiny engineer, ab breadboard ko simple way mein samjho.

**Breadboard = temporary connection board.** Isme holes random nahi hain. Usually ek row ke 5 holes andar se connected hote hain. Matlab us group ke kisi bhi hole mein jumper lagao, same electrical point milta hai. Centre wali khaali line ke across connection nahi hota — left aur right side separate hain.

**Power rail hai toh use karo, warna assume mat karo.** Red line usually positive hoti hai aur blue line usually GND. Mini breadboard mein rails ho bhi sakti hain, nahi bhi. Agar rail beech mein split hai toh ek end ka 3.3V doosre end tak automatically nahi jayega.

**NodeMCU ko force mat karna.** Agar board breadboard ke upar fit nahi ho raha, usko side mein rakho. Jumper wires se D-pins connect karo. Zor lagake pins ghusana is not engineering, it's board damage speedrun.

**Power ka simple rule:** ESP8266 ka 3V3 pin RC522 ke VCC ko jayega. RC522 ko VIN ya 5V bilkul nahi. Sabka GND common hona chahiye. USB cable unplug karke hi wire move karna.

**Abhi LCD ko hold pe rakho.** LCD ke piche I2C backpack ka voltage check karna zaroori hai. Agar uske SDA/SCL par 5V pull-up hai, ESP8266 ko damage ho sakta hai. Photo bheje bina uska VCC connect mat karna.

**Buzzer bhi pehle identify hoga.** Code passive piezo buzzer ke liye tone generate karta hai. Active buzzer ya high-current buzzer ko direct GPIO se connect karne ka guess nahi karenge.

### School lab mein exact order

1. **Only NodeMCU:** USB connect karo, Serial test upload karo. Serial Monitor 115200 baud pe kholo.
2. **Only RC522:** USB unplug karo, table ke according wires lagao, double-check karo, phir power do. UID test run karo.
3. **LCD:** sirf voltage/pull-up confirm hone ke baad connect karo. Pehle I2C scanner, then LCD test.
4. **Buzzer:** type/rating confirm karo, then buzzer test.
5. **Full system:** sab individual tests pass hone ke baad main attendance sketch upload karo.

One step at a time, okay? Catboy rule: ek time pe ek module, warna bug ka culprit identify karna mushkil ho jaata hai.
