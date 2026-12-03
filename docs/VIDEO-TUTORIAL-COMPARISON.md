# Tutorial ZIP vs Current RFID Attendance Project

## Source reviewed

The uploaded ZIP contains two source files, not the actual video file:

1. `rfid_Attendance_copy_20260731103427.ino` — ESP32 firmware.
2. `Google_Script.txt` — Google Apps Script backend.

This comparison is based on those exact source files and the current `main` branch of this repository.

## First: do not mix the two codebases

The tutorial code targets an **ESP32**. This project targets a **NodeMCU-style ESP8266**.

The tutorial's ESP32 pin assignments and libraries must not be copied into this ESP8266 project.

| Area | Tutorial ZIP | Current project |
|---|---|---|
| Controller | ESP32 | NodeMCU-style ESP8266 |
| Arduino Wi-Fi header | `WiFi.h` | `ESP8266WiFi.h` |
| HTTP client | ESP32 `HTTPClient.h` | ESP8266 `ESP8266HTTPClient.h` |
| RFID SS / RST | GPIO 5 / GPIO 4 | D8 / D0 |
| RC522 SPI | SCK 18, MISO 19, MOSI 23, SS 5 | D5, D6, D7, D8 |
| LCD I2C | SDA 21, SCL 22 | SDA D2, SCL D1 |
| Buzzer | GPIO 27 | D4 |
| Request | GET with UID in URL query | HTTPS POST with JSON body and API key |
| Apps Script handler | `doGet(e)` | `doPost(e)` for attendance; `doGet()` only reports API health |

The request formats are incompatible. Do not upload the tutorial's `Google_Script.txt` while keeping the current ESP8266 firmware, or vice versa.

## Attendance workflow

| Behavior | Tutorial ZIP | Current project |
|---|---|---|
| Read card UID | Yes | Yes |
| Find employee by UID | Yes | Yes |
| First scan = check-in | Yes | Yes |
| Second scan = check-out | Yes | Yes |
| Calculate worked time | Yes, from formatted time strings | Yes, from Date timestamps |
| Unknown-card capture | Yes, in `NEW_ID_FOUND` | Yes, in `New-User` |
| Repeat-scan protection | Global `lastUID` / `lastScan` variables and 5-second check | Local scan protection plus Apps Script CacheService and LockService |
| Work-duration setting | `MODE`, `MINUTES`, `HOURS` | `DEMO_MODE`, `DEMO_WORK_MINUTES`, `MIN_WORK_MINUTES` |
| Short-work behavior | Returns `EARLY_EXIT`, writes attempt flag and remarks | Records check-out and sends a warning email when enabled |
| Email warning | Helper exists but is not called; recipient is blank | Integrated after checkout when EMAIL_ENABLED and WARNING_EMAIL are configured |
| LCD result text | CHECK_IN, EARLY_EXIT, COMPLETED, INVALID_CARD etc. | Friendly 16x2 status messages |
| Buzzer feedback | One, two or three on/off beeps by result | Different success/error tones |

## Features the tutorial has that are not in the current schema

The tutorial's ATTENDANCE row has additional fields beyond the six columns in the current project:

- Early Exit flag.
- Present marker.
- Attendance status.
- Remarks.

The current project was built from the original requested six columns:
UID, NAME, DATE, CHECK-IN, CHECKOUT and WORKED TIME.

These extra status/remarks columns are optional enhancements, not missing original requirements.

## Early-exit behavior — important difference

The tutorial checks the minimum duration when a user scans for checkout. If the time is too short, it records the attempted checkout time, marks Early Exit as YES, writes a reason and returns `EARLY_EXIT`. A later scan can replace that attempted checkout time and re-evaluate the elapsed duration.

The current project does something different:
- It records the checkout time.
- It calculates actual worked duration.
- If duration is below the configured requirement, it sends a warning email when email is enabled.
- It returns `CHECKED_OUT`; it does not create an early-exit flag or remarks.

The initial project brief requested a warning email for short work time. It did not say to prevent checkout or keep an early-exit attempt open. Therefore the current behavior follows the original brief. Do not change it unless the team approves the early-exit workflow.

## Email implementation

The tutorial defines `sendAttendanceEmail(...)`, but:
- Its recipient string is empty.
- The function is not called from the attendance flow.
- Therefore the supplied code does not actually send an attendance email.

The current backend already has a real conditional email call after checkout. It requires:
- `EMAIL_ENABLED=TRUE`
- a non-empty `WARNING_EMAIL`
- a positive normal/demo threshold
- worked duration below that threshold

Email remains disabled by default.

## Settings comparison

Tutorial settings:
- MODE
- MINUTES
- HOURS

The tutorial reads MODE but does not use it to select a different threshold branch. It uses MINUTES/HOURS to calculate a minimum time.

Current project settings:
- MIN_WORK_MINUTES
- DEMO_MODE
- DEMO_WORK_MINUTES
- EMAIL_ENABLED
- WARNING_EMAIL
- TIME_ZONE
- SCAN_COOLDOWN_SECONDS

The current project has an explicit DEMO_MODE switch, so it is clearer than the tutorial's unused MODE value.

## Spreadsheet layout comparison

Tutorial tab names:
- ATTENDANCE
- EMPLOYEE
- SETTINGS
- NEW_ID_FOUND

Current project tab names:
- Attendance
- Employee
- Setting
- New-User

Do not rename one side's tabs to match the other without changing and testing its Apps Script.

The current Employee sheet keeps the requested extra fields: EMAIL, AGE, AVERAGE WORK TIME, POST and DEPARTMENT. The tutorial only looks up UID and NAME.

The current New-User sheet records UID, FIRST SEEN, LAST SEEN and SCAN COUNT, while the tutorial stores a date, UID and invalid-card label.

## Reliability and security comparison

Current project improvements over the tutorial:
- The device sends an API key in the POST body; the tutorial sends the UID in a GET URL and has no API-key check.
- Current attendance writes are protected by Apps Script LockService, which prevents concurrent executions from colliding in the protected section.
- Current unknown-card rows include first-seen, last-seen and scan count.
- Current email warning is actually called from the checkout flow when configured.
- Current backend validates the UID format.

One remaining hardening point: the current project uses Apps Script CacheService for its short scan cooldown. Google documents that cache entries may be removed before their requested expiry, so this is best-effort duplicate suppression, not a permanent guarantee. LockService protects concurrent sheet updates but is not itself a saved scan history. For stricter idempotency, a future change could store per-card/per-device last-scan timestamps in Script Properties or a dedicated sheet while under the script lock.

Also, current firmware still uses BearSSL `setInsecure()`. It encrypts the connection but does not authenticate the server certificate. Use a trusted network and synthetic test data until certificate validation is configured.

## What is already covered?

The current project already covers the tutorial's core school-demo requirements:
- ESP-side card reading.
- Wi-Fi communication.
- Google Sheets lookup and storage.
- New-card capture.
- Check-in and check-out.
- Worked-time calculation.
- Demo time threshold.
- LCD messages.
- Buzzer feedback.
- Configurable short-work email notification.

## Recommended follow-up list

| Priority | Item | Recommendation |
|---|---|---|
| Important hardening | Persistent duplicate/idempotency tracking | Improve after initial hardware test; CacheService is best-effort |
| Optional feature | Early-exit flag and remarks | Add only if team wants the tutorial's behavior |
| Optional feature | Present/status columns | Add only if these columns are wanted in reports |
| Optional polish | Different beep patterns for check-in, checkout and rejected cards | Can be added after buzzer is identified |
| Not missing | Actual warning email | Already implemented in current backend; configure and test it |
| Not missing | Demo mode | Already implemented with an explicit boolean switch |
| Not missing | Unknown-card capture | Already implemented with repeat-scan metadata |

## Current decision

Keep the current ESP8266 + POST JSON + API-key architecture. Do not import the tutorial's ESP32 sketch or GET-based Apps Script.

No attendance behavior has been changed as part of this comparison. The possible early-exit workflow and extra report columns remain optional decisions for the project owner.
