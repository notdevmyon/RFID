# Google Apps Script Backend

**Initial source added:** `backend/apps-script/Code.gs`.

The backend connects the ESP8266 to Google Sheets. Follow `backend/apps-script/README.md` for deployment and Script Properties.

## Request

The ESP8266 sends a JSON POST request:

```json
{
  "apiKey": "LOCAL_SECRET",
  "uid": "04A1B2C3",
  "deviceId": "SCHOOL-RFID-01",
  "action": "scan"
}
```

The API key is never stored in the Git repository. It must match the Apps Script `API_KEY` Script Property and the local, Git-ignored firmware `config.h`.

## Responses

The current backend returns JSON with:
- `ok`: whether the request was accepted.
- `status`: a machine-readable result.
- `message`: short LCD-friendly text.

Current statuses include `CHECKED_IN`, `CHECKED_OUT`, `UNKNOWN_CARD`, `ALREADY_COMPLETED`, `DUPLICATE_SCAN`, `UNAUTHORIZED`, `INVALID_UID`, `BUSY`, `ATTENDANCE_ERROR` and `ERROR`. The ESP8266 maps these to friendlier LCD messages such as CHECK-IN SAVED, SHIFT COMPLETE, CARD NOT FOUND and PLEASE WAIT.

## Implemented behavior

- Validates and normalizes RFID UIDs as hexadecimal strings.
- Finds registered users by UID in Employee.
- Stores unknown UIDs in New-User and updates their scan count/last-seen time.
- Creates one Attendance row per UID per date.
- First accepted scan records check-in.
- Second accepted scan records check-out and calculates worked duration.
- Later scans for a completed row return ALREADY_COMPLETED.
- Uses a script lock while reading/updating attendance.
- Uses a configurable short per-card cooldown to suppress accidental duplicate scans.
- Reads normal/demo work duration and email settings from Setting.
- Sends a warning email to the configured address after check-out when the completed duration is below the active threshold.

## Configuration defaults

The setup function adds initial defaults:
- `MIN_WORK_MINUTES=0`: warnings are disabled until a normal threshold is configured.
- `DEMO_MODE=FALSE`.
- `DEMO_WORK_MINUTES=1`.
- `EMAIL_ENABLED=FALSE`.
- `WARNING_EMAIL=`.
- `TIME_ZONE=Asia/Kolkata`.
- `SCAN_COOLDOWN_SECONDS=5`.

The team must choose the real work duration and test the demo duration. These are configurable values, not final policy decisions.

## Known behavior / pending decisions

- The first accepted scan of a date is check-in; the next is check-out. More scans on that date do not start another shift.
- A missed check-out remains incomplete; an administrator will need to correct it manually. There is no automatic overnight-shift handling yet.
- The current cooldown default is 5 seconds.
- Employee AVERAGE WORK TIME is stored but not used by the current threshold logic; the global Setting threshold is used.
- Email is disabled by default.
- The backend is a school-project baseline and has not yet been deployed or tested against the team's spreadsheet.

## Reliability and security notes

- The backend uses LockService for attendance row updates.
- The initial firmware uses BearSSL `setInsecure()`. HTTPS is encrypted, but the device does not validate the server certificate. Use a trusted network and synthetic data only until CA certificate validation is implemented.
- The API key is an additional access check, not a substitute for TLS certificate verification.
- Do not commit real email addresses, personal employee/student records, Wi-Fi credentials, Apps Script deployment secrets or API keys.
