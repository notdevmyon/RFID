# RFID Attendance System — Project Diary

This file is the source of truth for project progress. Add a dated entry after every meaningful work session.

## Current status

- **Project:** RFID-based attendance system for a school demonstration.
- **Controller:** ESP8266 Wi-Fi development board.
- **Reader:** MFRC522 / RC522 RFID module.
- **Output:** I2C LCD and buzzer.
- **Backend:** Google Apps Script connected to Google Sheets.
- **IDE:** Not selected or installed yet.
- **Progress reported by team:** Coding has started, but it is not working.
- **Hardware access:** School lab, usually 3–4 hours per session.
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

## Rules for future entries

- Record only work actually completed and tests actually performed.
- Mark unverified wiring/code as **unverified**, not working.
- Include error messages and the exact fix when debugging.
- Do not commit Wi-Fi passwords, Google credentials, API secrets, real email addresses or personal employee/student data.
- Ask before changing hardware, adding major features or changing the agreed scope.
