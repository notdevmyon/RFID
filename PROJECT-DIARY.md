# RFID Attendance System — Project Diary

This file is the source of truth for project progress. Add a dated entry after every meaningful work session.

## Current status

- **Project:** RFID-based attendance system for a school demonstration.
- **Controller:** ESP8266 Wi-Fi development board.
- **Reader:** MFRC522 / RC522 RFID module.
- **Output:** I2C LCD and buzzer.
- **Backend:** Google Apps Script connected to Google Sheets.
- **IDE:** Arduino IDE 2 recommended; installation pending.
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

## Rules for future entries

- Record only work actually completed and tests actually performed.
- Mark unverified wiring/code as **unverified**, not working.
- Include error messages and the exact fix when debugging.
- Do not commit Wi-Fi passwords, Google credentials, API secrets, real email addresses or personal employee/student data.
- Ask before changing hardware, adding major features or changing the agreed scope.
