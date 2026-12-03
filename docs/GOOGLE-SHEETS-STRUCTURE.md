# Google Sheets Structure

The spreadsheet is planned to contain four tabs. Column names below reflect the team's initial specification; they may be refined with approval.

## Attendance

| Column | Meaning |
|---|---|
| UID | RFID card identifier |
| Name | Registered person's name |
| Date | Attendance date |
| Check-in | First accepted check-in time |
| Check-out | Accepted check-out time |
| Worked Time | Difference between check-in and check-out |

A decision is still required on whether each day has one row per UID and how repeat scans are handled.

## Employee

| Column | Meaning |
|---|---|
| UID | Registered RFID card identifier |
| Name | Person's name |
| Email | Email address for notifications |
| Age | Age |
| Average Work Time | Expected/average working duration |
| Post | Role or post |
| Department | Department |

## New-User

Stores the UID of a card that is not present in Employee. The operator can use this UID to create an Employee record manually.

Consider recording first-seen time and avoiding duplicate UID rows; confirm with the team before adding columns.

## Setting

Planned parameters:
- Required working duration
- Demo Mode enabled/disabled
- Demo duration
- Notification email/configuration

The exact cell layout and data types must be agreed before firmware depends on cell coordinates. Prefer named keys or a clearly documented key/value table over scattered magic cell addresses.

## Backend responsibilities

Google Apps Script should:
- Validate incoming requests.
- Look up employee UIDs.
- Register unknown UIDs in New-User without creating duplicate entries.
- Create/update attendance rows consistently.
- Calculate worked duration.
- Read settings.
- Send warning email when the agreed rule is met.
- Return structured success or error responses to the ESP8266.

## Privacy and security

Do not store real student/employee records in the Git repository. Do not commit deployed web-app URLs containing secrets, API tokens, Wi-Fi passwords or email credentials. Use test data and placeholders in documentation.
