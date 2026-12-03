# Google Sheets Structure

The current Apps Script implementation expects four tabs with the headers below. Keep the header names intact; the backend reads columns by header name.

## Attendance

| Column | Meaning |
|---|---|
| UID | Normalized hexadecimal RFID UID |
| NAME | Registered person's name |
| DATE | Date key in `yyyy-MM-dd` format, using the configured timezone |
| CHECK-IN | Check-in timestamp |
| CHECKOUT | Check-out timestamp |
| WORKED TIME | Elapsed duration stored as a Sheets duration and displayed as `[h]:mm` |

Current behavior is one row per UID per date. The first accepted scan creates the row and records check-in. The next accepted scan fills check-out and worked time. Later scans that day return ALREADY_COMPLETED.

## Employee

| Column | Meaning |
|---|---|
| UID | Registered RFID card identifier |
| NAME | Person's name |
| EMAIL | Email address stored for future use |
| AGE | Age |
| AVERAGE WORK TIME | Employee's average duration; currently stored but not used by the global threshold logic |
| POST | Role or post |
| DEPARTMENT | Department |

The UID should be stored as **Plain text**, without spaces or punctuation. Format the Employee UID column as Plain text before entering card IDs so leading zeroes are preserved. Example test UID: `04A1B2C3`.

## New-User

| Column | Meaning |
|---|---|
| UID | Unknown card identifier |
| FIRST SEEN | First time the unknown UID was scanned |
| LAST SEEN | Most recent scan time |
| SCAN COUNT | Number of accepted scans recorded for this UID |

Unknown UIDs are stored once. Later scans update LAST SEEN and SCAN COUNT.

## Setting

The Apps Script setup function creates these key/value settings:

| KEY | Default | Meaning |
|---|---|---|
| MIN_WORK_MINUTES | 0 | Normal required duration. 0 disables warning checks. |
| DEMO_MODE | FALSE | When TRUE, uses DEMO_WORK_MINUTES instead. |
| DEMO_WORK_MINUTES | 1 | Short demonstration threshold. |
| EMAIL_ENABLED | FALSE | Enables warning emails after checkout. |
| WARNING_EMAIL | blank | Destination address for warning email. |
| TIME_ZONE | Asia/Kolkata | Timezone used for the attendance date. |
| SCAN_COOLDOWN_SECONDS | 5 | Suppresses repeated scans of the same UID within this period. |

The team must set MIN_WORK_MINUTES to its intended real value. EMAIL_ENABLED must remain FALSE until the destination and test behavior are confirmed.

## Backend responsibilities

Google Apps Script:
- Validates and normalizes the incoming UID.
- Looks up the UID in Employee.
- Adds unknown UIDs to New-User without duplicate rows.
- Creates and updates Attendance rows.
- Calculates worked duration.
- Reads normal/demo settings.
- Sends a warning email after checkout when the duration is below the active threshold and email is enabled.
- Uses a lock while updating attendance data.

## Pending decisions / limitations

- One check-in and one check-out per UID per date are currently supported.
- Missed check-outs require manual correction.
- Multiple shifts per day and overnight shifts are not implemented.
- Employee AVERAGE WORK TIME is not yet used as an individual threshold.
- The normal work duration is not chosen; default 0 keeps warnings disabled.
- Demo Mode uses a short duration threshold. It does not fake timestamps or automatically check out a card.

## Privacy

Use synthetic records for testing. Do not commit real employee/student names, UID lists, ages, email addresses or attendance records to Git.
