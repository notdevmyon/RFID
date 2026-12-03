# Test Results

Only mark a test **PASS** after it has been run on the actual target hardware or deployed backend. A source file existing or a code review is not a test pass.

## Current test status

| Test | Status | Notes |
|---|---|---|
| Arduino IDE installation | NOT STARTED | Arduino IDE 2 recommended |
| ESP8266 board package | NOT STARTED | |
| ESP8266 detected over USB | NOT TESTED | Exact board and USB bridge unknown |
| Serial test compiles | NOT TESTED | Sketch committed |
| Serial test uploads | NOT TESTED | |
| Serial Monitor output | NOT TESTED | 115200 baud |
| I2C scan | NOT TESTED | Sketch committed; board and LCD wiring unverified |
| LCD display | NOT TESTED | Address defaults to 0x27 in test sketch |
| RC522 version/UID read | NOT TESTED | Sketch committed; 3.3V only |
| Buzzer | NOT TESTED | Buzzer type/rating unknown |
| Integrated firmware compiles | NOT TESTED | Requires libraries and local config.h |
| Wi-Fi connection | NOT TESTED | Requires school Wi-Fi settings |
| Apps Script deployment | NOT TESTED | Code committed; Script Properties required |
| Google Sheets read/write | NOT TESTED | |
| Unknown card registration | NOT TESTED | |
| Check-in/check-out | NOT TESTED | |
| Worked-time calculation | NOT TESTED | |
| Warning email | NOT TESTED | Disabled by default |
| Demo Mode | NOT TESTED | |

## Test entry template

### YYYY-MM-DD — Test name

- Hardware:
- Firmware/backend version:
- Setup:
- Steps:
- Expected:
- Actual:
- Result: PASS / FAIL / BLOCKED
- Evidence/log:
- Follow-up:
