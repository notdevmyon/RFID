# Google Apps Script Backend

## 1. Create the Google Spreadsheet

Create a blank Google Spreadsheet. Copy its ID from the URL:

`https://docs.google.com/spreadsheets/d/SPREADSHEET_ID/edit`

In Apps Script, create a project and add the contents of `Code.gs`. Enable the manifest file and use the supplied `appsscript.json`.

## 2. Add Script Properties

In Apps Script open Project Settings > Script Properties. Add:

| Property | Value |
|---|---|
| SPREADSHEET_ID | ID copied from the spreadsheet URL |
| API_KEY | A long random secret of at least 16 characters |

The API_KEY must exactly match the value in the ESP8266's local `config.h`. Never commit or share that file or the key.

## 3. Initialize the spreadsheet

1. Select the `setupProjectSheets` function in the Apps Script editor.
2. Run it and approve the requested Google permissions.
3. Confirm that the four tabs exist: Attendance, Employee, New-User and Setting.
4. Add employee test records manually in Employee. Use synthetic details, not real personal data.

The setup function creates missing tabs and headers, and adds missing default settings. It does not replace existing data.

## 4. Configure the Setting tab

The setup function inserts these initial values:

| KEY | Initial value | Meaning |
|---|---|---|
| MIN_WORK_MINUTES | 0 | Required work duration; 0 disables warnings |
| DEMO_MODE | FALSE | Use the normal duration |
| DEMO_WORK_MINUTES | 1 | Minimum duration used when demo mode is TRUE |
| EMAIL_ENABLED | FALSE | Warning emails disabled initially |
| WARNING_EMAIL | blank | Add a test destination address before enabling email |
| TIME_ZONE | Asia/Kolkata | Attendance date/time zone |
| SCAN_COOLDOWN_SECONDS | 5 | Repeated scans of the same card inside this period are ignored |

Set MIN_WORK_MINUTES to the intended normal work duration before a real demonstration. DEMO_MODE=TRUE uses DEMO_WORK_MINUTES instead, allowing a short test cycle. EMAIL_ENABLED remains FALSE until an email address and test plan are configured.

The code uses one Attendance row per UID per date: first accepted scan is check-in, second is check-out, and further scans return ALREADY_COMPLETED.

## 5. Deploy the Web App

1. Click Deploy > New deployment.
2. Select Web app.
3. Execute as: Me (the spreadsheet owner).
4. Choose an access setting that permits the ESP8266 to reach the endpoint. For a school demo this may require access by anyone; the API key is checked in the POST body.
5. Deploy and copy the URL ending in `/exec`.
6. Paste it into the local firmware `config.h` as `APPS_SCRIPT_URL`.

Do not paste the API key into source code committed to GitHub. The key belongs in Script Properties and the local ignored config file.

## 6. Test

- Open the Web App URL in a browser. The GET response should report that the API is online.
- Add a synthetic Employee row containing a test RFID UID (8–20 hexadecimal characters).
- Scan the UID using the integrated firmware.
- Check the Attendance tab for check-in.
- Wait for the configured demonstration duration, then scan again for check-out.
- Test an unknown UID and confirm it appears once in New-User.

## Security note

The initial ESP8266 firmware disables TLS certificate validation to simplify the first school demonstration. Do not use real personal or attendance data over an untrusted network until certificate validation is configured. The API key is an additional access check, not a substitute for TLS server verification.
