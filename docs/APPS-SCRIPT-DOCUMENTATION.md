# Google Apps Script Backend

**Status: Not implemented or inspected yet.** This document records the intended responsibilities. Update it as the actual script is developed and tested.

## Role

Apps Script is the web API between the ESP8266 and Google Sheets. The ESP8266 should not connect directly to spreadsheet cells.

## Planned request operations

The exact request format will be chosen before implementation. The initial logical operations are:

- Identify a card UID.
- Record check-in or check-out for a registered UID.
- Add an unknown UID to New-User.
- Read required settings where needed.

## Response requirements

Return a predictable response that the ESP8266 can parse. Each response should include:
- Whether the request succeeded.
- A short status code, such as REGISTERED, UNKNOWN_CARD, CHECKED_IN, CHECKED_OUT or ERROR.
- A human-readable message suitable for the LCD.
- Optional relevant attendance values, such as worked duration.

The exact JSON schema is not finalized.

## Implementation requirements

- Validate all input fields.
- Normalize UID formatting consistently.
- Avoid duplicate New-User entries.
- Prevent duplicate check-in/check-out rows from rapid repeated requests.
- Use a consistent date/time zone for attendance.
- Calculate worked duration using real timestamps, not formatted display strings.
- Handle missing employee records and malformed requests safely.
- Do not expose stack traces or secrets in device responses.
- Use LockService or another appropriate concurrency control when multiple requests could update the same attendance data.
- Keep the deployed web app's access settings and URL documented without committing secrets.

## Email warnings

The backend may send a warning when the completed worked duration is below the configured requirement. The team must decide whether this happens immediately at check-out and how Demo Mode affects the rule.

## Security and privacy

A deployed Apps Script web app is an internet-accessible endpoint depending on its deployment settings. Do not assume that an obscure URL alone provides strong authentication. We must decide on a simple request-authentication approach suitable for this school demo, without publishing the secret in Git. Do not store real personal records in test fixtures.

## Test cases

- Registered UID lookup.
- Unknown UID registration.
- Duplicate unknown UID scan.
- Check-in.
- Check-out and worked-time calculation.
- Rapid duplicate request.
- Invalid/missing UID.
- Invalid operation.
- Missing or malformed settings.
- Email warning threshold.
- Demo Mode behavior.
