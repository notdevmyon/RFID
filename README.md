# RFID Attendance System

A school-scale RFID attendance prototype using a NodeMCU-style ESP8266, MFRC522 RFID reader, I2C LCD, buzzer, Google Apps Script and Google Sheets.

## Current status

- **Board reference:** NodeMCU-style ESP8266 with ESP-12E/ESP-12F family module; physical board still needs a label check.
- **Firmware:** Integrated sketch and five separate diagnostic sketches are committed.
- **Backend:** Initial Apps Script source is committed.
- **Documentation:** Easy installation, hardware connections and breadboard guides are available.
- **Verification:** Apps Script syntax has been checked. Firmware compilation, Apps Script deployment and physical hardware tests are still pending.

## Download for a school computer or pendrive

Log in to GitHub, open the repository, choose **Code → Download ZIP**, extract the folder and copy it to the pendrive. You can also use the [main branch ZIP](https://github.com/notdevmyon/RFID/archive/refs/heads/main.zip) while signed in.

## Start here

1. Read [PROJECT-DIARY.md](PROJECT-DIARY.md).
2. Review [the supplied ESP32 tutorial comparison](docs/VIDEO-TUTORIAL-COMPARISON.md) before borrowing code from other tutorials.
3. **Before wiring, read [COMPLETE WIRING GUIDE](docs/COMPLETE-WIRING-GUIDE.md).** It is the master reference for every board/module connection and includes instructions for school lab helpers and other AI assistants.
4. Follow [Easy installation and first test](docs/INSTALLATION-AND-FIRST-TEST.md).
5. Follow [Breadboard setup](docs/BREADBOARD-SETUP.md).
6. Check [Hardware connections](docs/HARDWARE-CONNECTIONS.md).
5. Review [Project overview](docs/PROJECT-OVERVIEW.md).
6. Follow [Apps Script setup](backend/apps-script/README.md).
7. Record actual outcomes in [Test results](testing/TEST-RESULTS.md).

## Friend handoff folder

A compact code-only handoff for sharing with a teammate is available in [`friend-share/`](friend-share/EXPLANATION.md). It contains the main firmware, diagnostic sketches, Apps Script backend, safe config template and one short explanation file.

## Source code

- [Integrated ESP8266 sketch](firmware/esp8266/RFID_Attendance/RFID_Attendance.ino)
- [Firmware configuration template](firmware/esp8266/RFID_Attendance/config.example.h)
- [Diagnostic sketches](firmware/esp8266/tests/)
- [Google Apps Script backend](backend/apps-script/Code.gs)

## Fixed hardware

NodeMCU-style ESP8266, MFRC522/RC522 RFID reader, RFID cards, I2C LCD, buzzer, breadboard, jumper wires and the available USB cable.

No hardware replacements or major scope changes without team approval.

## Safety and privacy

- RC522 power must be 3.3V.
- ESP8266 GPIO is 3.3V logic; never apply 5V to a GPIO.
- Confirm the LCD backpack's supply and I2C pull-up voltage before connecting it.
- Confirm the buzzer type and current before connecting it to a GPIO.
- The default pin map assumes NodeMCU D0–D8 labels. Confirm the physical board before wiring.
- The initial firmware does not validate the HTTPS server certificate. Use a trusted network and synthetic test data until that is improved.
- Never commit Wi-Fi passwords, Google credentials, API keys, real email addresses or personal attendance records. The local `config.h` is Git-ignored.
