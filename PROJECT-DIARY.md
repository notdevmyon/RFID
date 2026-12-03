# RFID Attendance System — Project Diary

This file is the source of truth for project progress. Add a dated entry after every meaningful work session.

## Current status

- **Project:** RFID-based attendance system for a school demonstration.
- **Controller:** ESP8266 Wi-Fi development board.
- **Reader:** MFRC522 / RC522 RFID module.
- **Output:** I2C LCD and buzzer.
- **Backend:** Google Apps Script connected to Google Sheets.
- **IDE:** Arduino IDE 2 recommended; installation pending.
- **Board reference:** NodeMCU-style ESP8266 with ESP-12E/ESP-12F family module; clear reference shows D0–D8 labels and micro-USB. Exact physical revision still needs confirmation.
- **Firmware:** Initial ESP8266 source and diagnostic sketches are committed; not yet compiled or hardware-tested.
- **Backend:** Initial Google Apps Script source is committed; not yet deployed or tested against a real spreadsheet.
- **Progress reported by team:** Earlier code was not present in the repository when inspected; the new starter baseline is now in GitHub.
- **Hardware access:** School lab, usually 3–4 hours per session; current work is being prepared remotely for the next school test session.
- **Hardware constraint:** Use only the equipment already listed by the team. Do not propose replacements or major scope changes without asking.

## Confirmed hardware

- ESP8266 development board (Wi-Fi)
- MFRC522 / RC522 RFID reader
- RFID cards
- I2C LCD
- Buzzer
- Breadboard
- Jumper wires
- USB printer cable

## Planned Google Sheets tabs

1. **Attendance:** UID, Name, Date, Check-in, Check-out, Worked Time.
2. **Employee:** UID, Name, Email, Age, Average Work Time, Post, Department.
3. **New-User:** UIDs from cards not yet registered.
4. **Setting:** Work-hour requirement, Demo Mode, Demo Time and email configuration.

## Agreed initial workflow

1. Reader scans a card and obtains its UID.
2. ESP8266 sends the UID to the Apps Script backend over Wi-Fi.
3. Backend checks the Employee sheet.
4. Unknown UID is added to New-User for manual registration.
5. Registered UID is matched to an employee and attendance is recorded.
6. LCD and buzzer provide feedback.
7. If worked time is below the configured requirement, the backend can send a warning email. Demo Mode may shorten the wait for demonstrations.

## Diary entries

### 2026-12-03 — Project kickoff and repository inspection

**Completed**
- Confirmed access to the private GitHub repository `notdevmyon/RFID`.
- Confirmed default branch is `main`.
- Inspected the repository README, root directory, branch list and latest commit.
- Confirmed the repository initially contained documentation only; no firmware or Apps Script source was present in the repository tree.
- Recorded the hardware, spreadsheet plan, workflow and current development status.
- Set up the project documentation structure.

**Current findings**
- Existing code that was started elsewhere still needs to be supplied or committed before it can be debugged.
- Development environment is not installed/selected yet.
- Wiring has not been verified from an actual board/module pin-label inspection.
- No hardware test has been marked successful yet.

**Next tasks**
1. Identify the exact ESP8266 board variant and pin labels from a clear photo.
2. Install Arduino IDE 2 and the ESP8266 board package.
3. Recover and commit the team's existing firmware and Apps Script, if available.
4. Test the ESP8266 alone over USB/Serial.
5. Test RC522, LCD and buzzer individually before integrating.
6. Agree on attendance edge cases before implementing final attendance logic.

### 2026-12-03 — Remote coding baseline created

**Completed**
- Added the integrated ESP8266 RFID attendance sketch at `firmware/esp8266/RFID_Attendance/RFID_Attendance.ino`.
- Added a local-only configuration template. Real Wi-Fi credentials and API keys are excluded from Git.
- Added five standalone diagnostic sketches: USB/Serial, I2C scanner, LCD, RC522 UID and buzzer.
- Added the initial Google Apps Script backend at `backend/apps-script/Code.gs`.
- Added spreadsheet setup, Script Properties, deployment and testing instructions.
- Updated spreadsheet setup to append missing required headers without overwriting existing column data.
- Added a provisional NodeMCU-style pin map to the code and docs.
- Updated the README, development setup, hardware notes, Apps Script documentation, troubleshooting log and test matrix.
- Corrected UID separator normalization and adjusted the HTTP client timeout.

**Current implementation behavior**
- First accepted registered-card scan for a date records check-in.
- Second accepted scan records check-out and worked duration.
- Further scans after checkout return ALREADY_COMPLETED.
- Unknown UIDs are recorded once in New-User; later scans update last-seen and scan count.
- Demo Mode switches the threshold to DEMO_WORK_MINUTES.
- Warning email is disabled by default and requires explicit settings.
- A configurable 5-second per-card scan cooldown is present.

**Important assumptions / not yet approved by physical test**
- Default pin labels assume a NodeMCU/Wemos-style ESP8266. The actual board has not been identified.
- LCD I2C address defaults to 0x27 and dimensions default to 16x2.
- Buzzer code assumes a piezo-style buzzer suitable for a GPIO tone signal.
- The current attendance model is one row per UID per date: one check-in and one check-out. Overnight shifts and multiple shifts per day are not implemented.
- The default normal work threshold is 0 minutes, so warning emails stay disabled until the team configures a threshold.
- Demo work threshold defaults to 1 minute.
- Scan cooldown defaults to 5 seconds.
- Initial firmware uses HTTPS with server certificate validation disabled for the first school demo. Use a trusted network and synthetic data only until certificate validation is added.

**Verification**
- GitHub writes and repository contents were verified.
- Apps Script JavaScript syntax and the Apps Script manifest JSON were parsed successfully; this is not an execution test in Google's runtime.
- Firmware has NOT been compiled with Arduino IDE/ESP8266 toolchain.
- No modules have been connected or tested.
- Apps Script has NOT been deployed or run against a spreadsheet.
- No test is marked PASS until the team confirms it on hardware.

**Next school-session tasks**
1. Confirm exact ESP8266 board model and pin labels.
2. Install Arduino IDE 2 and the ESP8266 core.
3. Compile/upload the Serial test with the board only.
4. Run I2C scanner and record the LCD address.
5. Test the LCD, RC522 and buzzer independently.
6. Configure/deploy Apps Script using synthetic test data.
7. Compile and test the integrated sketch only after the individual modules pass.
8. Send exact error logs and outcomes so the code can be updated.

### 2026-12-03 — Board analysis, firmware polish and breadboard guide

**Completed**
- Inspected the readable Quartz Components board reference. It matches a NodeMCU-style ESP8266 development board with an ESP-12E/ESP-12F family module, D0–D8 labels, RST/FLASH buttons and micro-USB.
- Recorded that USB-to-serial bridge chips vary by revision; the clear photo appears to show CP2102, while other clones may use CH340.
- Recorded that the supplied first two image URLs could not be loaded by the image viewer; board identification is based on the readable third photo plus official NodeMCU pin documentation.
- Updated the integrated firmware with friendlier 16x2 LCD status messages, Wi-Fi auto-reconnect configuration, reader-detection retry and explicit offline/reader-unavailable messages.
- Changed HTTP redirect handling to force-follow for the Apps Script POST flow.
- Improved Apps Script numeric setting handling so malformed work-duration/cooldown values fall back safely.
- Removed line and block comments from the firmware, configuration template, diagnostic sketches and Apps Script source as requested.
- Added `docs/BREADBOARD-SETUP.md` with the NodeMCU map, breadboard layout, staged connections, safety checks and Hinglish catboy walkthrough.
- Added `docs/INSTALLATION-AND-FIRST-TEST.md` with Arduino IDE setup, the NodeMCU board profile, required libraries, USB port checks and the first upload.
- Added a GitHub ZIP download link for copying the private project to a school PC or pendrive.
- Clarified that Employee UID cells must be formatted as Plain text to preserve leading zeroes.
- Updated hardware, development setup, firmware README and root README to link the new guides.

**Current pin plan**
- RC522: D8/SS, D5/SCK, D6/MISO, D7/MOSI, D0/RST, 3V3 and GND.
- LCD: D2/SDA, D1/SCL and GND; LCD supply is intentionally not finalized until its backpack voltage/pull-ups are checked.
- Buzzer: D4 signal and GND only after its type/current is confirmed.

**Review findings and caveats**
- D8/GPIO15, D3/GPIO0 and D4/GPIO2 are ESP8266 boot-strap pins. Their startup levels matter; the guide documents the required levels and troubleshooting.
- The board photo uses micro-USB. A square-ended USB-B printer cable would not fit; check the actual cable connector before school.
- The buzzer sketch uses `tone()` and assumes a suitable passive piezo buzzer.
- Firmware still uses BearSSL `setInsecure()` for the first Apps Script demo; TLS certificate authentication is not yet implemented.
- The Apps Script backend still supports one check-in and one check-out per UID per date. Overnight shifts and multiple daily shifts remain outside the current scope.

**Verification**
- All tracked firmware and Apps Script source files were checked for remaining line/block comments; none were found.
- Apps Script source passed a JavaScript syntax parse after the settings changes.
- Arduino firmware has NOT been compiled with Arduino IDE/ESP8266 toolchain.
- No physical board, LCD, RC522 or buzzer tests have been performed.
- Apps Script has NOT been deployed against the team's spreadsheet.

**Next**
1. Confirm the actual board label and USB connector at school.
2. Install Arduino IDE 2 and the ESP8266 board package using the new easy guide.
3. Run the Serial test with the board only.
4. Test the RC522 separately.
5. Send photos of the LCD backpack and buzzer before connecting either.
6. Run the I2C scanner/LCD and buzzer tests after electrical checks.
7. Compile the integrated sketch and report the first error/result.

### 2026-12-03 — Complete connection guide for school lab and AI handoff

**Completed**
- Added `docs/COMPLETE-WIRING-GUIDE.md` as the master wiring reference.
- Documented every planned connection for the NodeMCU-style ESP8266, RC522, I2C LCD, buzzer, USB cable and breadboard.
- Added the D-label-to-GPIO mapping and distinguished RC522 SDA/SS from LCD I2C SDA.
- Added common-ground and breadboard terminal-strip/power-rail instructions.
- Added power, boot-strap pin, LCD I2C voltage and buzzer current precautions.
- Added the exact staged connection/test order and a troubleshooting table.
- Added a dedicated handoff contract for another AI or the school computer agent: read the guide, preserve the pin plan, do not guess missing hardware facts, and record only verified tests.
- Linked the master guide from the README and made HARDWARE-CONNECTIONS.md a short entry point to avoid conflicting wiring instructions.

**Important unresolved physical checks**
- The NodeMCU board family is identified from the clear supplied reference photo, but the exact physical revision and USB bridge chip still need checking.
- Confirm that the cable end is micro-USB; a square USB-B printer connector does not fit the pictured board.
- LCD VCC remains intentionally unassigned until the backpack and I2C pull-up voltage are identified.
- Buzzer remains conditional until its type and current rating are known.
- D8/ GPIO15 and D4/GPIO2 boot-strap behavior must be considered during the physical test.

**Verification**
- Guide and README commits were verified in the private repository.
- No physical connection has been marked PASS.

### 2026-12-03 — Friend-share code-only handoff folder

**Completed**
- Created `friend-share/` for sharing source code with a teammate.
- Added the integrated ESP8266 attendance sketch and safe `config.example.h` template.
- Added all five standalone hardware diagnostic sketches.
- Added the Google Apps Script backend and its project manifest.
- Added one short `EXPLANATION.md` describing the folder contents, setup, safety notes and project verification status.
- Linked the folder from the main README.
- Compared all nine copied source/config files against their main project counterparts; every copy matches exactly.
- Confirmed that no local `config.h` containing Wi-Fi/API secrets is present in the handoff folder.

**Handoff contents**
- `friend-share/esp8266/`
- `friend-share/apps-script/`
- `friend-share/EXPLANATION.md`

**Verification**
- All 10 expected handoff files are present in GitHub.
- All nine code/config copies match their canonical project files.
- No secrets file was copied.
- Firmware/hardware verification status is unchanged: not yet compiled or physically tested.

### 2026-12-03 — Compare supplied tutorial ZIP with current system

**Source inspected**
- The uploaded ZIP contains `rfid_Attendance_copy_20260731103427.ino` and `Google_Script.txt`.
- No actual video file was present in the ZIP.
- The supplied sketch and Apps Script are for ESP32, not ESP8266.

**Completed**
- Compared hardware pin assignments, Arduino libraries, request format, Apps Script handlers, spreadsheet tabs/columns, attendance workflow, duplicate protection, settings, emails, LCD and buzzer feedback.
- Added `docs/VIDEO-TUTORIAL-COMPARISON.md` with the detailed comparison and optional follow-up list.
- Linked the comparison from README.

**Main findings**
- Tutorial uses ESP32-specific Wi-Fi/HTTP headers and GPIO assignments; it must not be mixed with this NodeMCU ESP8266 build.
- Tutorial sends GET requests with UID in the URL and uses Apps Script doGet; current project uses HTTPS POST JSON with API key and doPost.
- Tutorial uses ATTENDANCE/EMPLOYEE/SETTINGS/NEW_ID_FOUND and an 11-column attendance row; current project uses Attendance/Employee/Setting/New-User and the originally requested six attendance fields.
- Tutorial's early-exit flag/status/remarks are not in the current schema. Current system records checkout and sends a configured warning email if worked time is below the threshold.
- Tutorial contains a sendAttendanceEmail helper with a blank recipient, but the helper is not called by the attendance flow. Current backend has a conditional email call and configured recipient.
- Tutorial's MODE setting is read but does not select a different threshold branch. Current project has an explicit DEMO_MODE switch.
- Current backend uses LockService for concurrent updates and CacheService for short duplicate suppression. CacheService is best-effort and can evict entries before expiry, so persistent idempotency is a future hardening option.
- The original project brief requested a warning email, not checkout prevention. Early-exit state and report columns remain optional until approved.

**Decision**
- Keep the existing ESP8266 + POST JSON + API-key architecture.
- Do not copy the tutorial ESP32 pin map or GET-based Apps Script into this repository.
- No attendance workflow code was changed as part of this comparison.


## Rules for future entries

- Record only work actually completed and tests actually performed.
- Mark unverified wiring/code as **unverified**, not working.
- Include error messages and the exact fix when debugging.
- Do not commit Wi-Fi passwords, Google credentials, API secrets, real email addresses or personal employee/student data.
- Ask before changing hardware, adding major features or changing the agreed scope.
