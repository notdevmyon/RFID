/**
 * RFID Attendance System — Google Apps Script backend
 *
 * Script Properties required:
 *   SPREADSHEET_ID = ID from the Google Spreadsheet URL
 *   API_KEY        = same random key configured in firmware/config.h
 *
 * Deploy as a Web App that executes as the project owner.
 * The ESP8266 sends POST JSON: { apiKey, uid, deviceId, action: "scan" }.
 */

const APP_VERSION = "0.1.0";

const SHEET_HEADERS = {
  Attendance: ["UID", "NAME", "DATE", "CHECK-IN", "CHECKOUT", "WORKED TIME"],
  Employee: ["UID", "NAME", "EMAIL", "AGE", "AVERAGE WORK TIME", "POST", "DEPARTMENT"],
  "New-User": ["UID", "FIRST SEEN", "LAST SEEN", "SCAN COUNT"],
  Setting: ["KEY", "VALUE", "DESCRIPTION"]
};

const DEFAULT_SETTINGS = [
  ["MIN_WORK_MINUTES", "0", "Required work duration in minutes. 0 disables warning checks until configured."],
  ["DEMO_MODE", "FALSE", "TRUE uses DEMO_WORK_MINUTES instead of MIN_WORK_MINUTES."],
  ["DEMO_WORK_MINUTES", "1", "Short work duration in minutes for a controlled demonstration."],
  ["EMAIL_ENABLED", "FALSE", "TRUE enables warning emails after checkout."],
  ["WARNING_EMAIL", "", "Destination email address for short-work warnings."],
  ["TIME_ZONE", "Asia/Kolkata", "Timezone used to determine the attendance date."],
  ["SCAN_COOLDOWN_SECONDS", "5", "Repeated scans of the same UID inside this period are ignored."]
];

function doGet() {
  return jsonOutput_({
    ok: true,
    service: "RFID Attendance API",
    version: APP_VERSION,
    message: "API is online. Send a POST request to record a card scan."
  });
}

function doPost(e) {
  try {
    const request = JSON.parse(e && e.postData && e.postData.contents
      ? e.postData.contents
      : "{}");

    const props = PropertiesService.getScriptProperties();
    const expectedKey = props.getProperty("API_KEY");

    if (!expectedKey || String(request.apiKey || "") !== expectedKey) {
      return jsonOutput_({
        ok: false,
        status: "UNAUTHORIZED",
        message: "Device is not authorised."
      });
    }

    if (String(request.action || "") !== "scan") {
      return jsonOutput_({
        ok: false,
        status: "INVALID_ACTION",
        message: "Unsupported request."
      });
    }

    const uid = normalizeUid_(request.uid);
    if (!uid) {
      return jsonOutput_({
        ok: false,
        status: "INVALID_UID",
        message: "Card UID is invalid."
      });
    }

    const spreadsheetId = props.getProperty("SPREADSHEET_ID");
    if (!spreadsheetId) {
      throw new Error("Missing SPREADSHEET_ID Script Property.");
    }

    const ss = SpreadsheetApp.openById(spreadsheetId);
    const settings = readSettings_(ss);
    const timeZone = settings.TIME_ZONE || Session.getScriptTimeZone() || "Asia/Kolkata";
    const now = new Date();
    const dateKey = Utilities.formatDate(now, timeZone, "yyyy-MM-dd");
    const cooldownSeconds = Math.min(60, Math.floor(Math.max(0, Number(settings.SCAN_COOLDOWN_SECONDS || 5))));

    const lock = LockService.getScriptLock();
    if (!lock.tryLock(8000)) {
      return jsonOutput_({
        ok: false,
        status: "BUSY",
        message: "System is busy. Please scan again."
      });
    }

    let result;
    let warningEmail = null;

    try {
      const cache = CacheService.getScriptCache();
      const cacheKey = "scan:" + uid;
      if (cooldownSeconds > 0 && cache.get(cacheKey)) {
        result = {
          ok: false,
          status: "DUPLICATE_SCAN",
          message: "Wait before scanning again."
        };
      } else {
        result = processAttendanceScan_(ss, settings, uid, now, dateKey, timeZone);
        if (cooldownSeconds > 0) {
          cache.put(cacheKey, "1", cooldownSeconds);
        }
        warningEmail = result.warningEmail || null;
        delete result.warningEmail;
      }
      SpreadsheetApp.flush();
    } finally {
      lock.releaseLock();
    }

    if (warningEmail) {
      try {
        MailApp.sendEmail(
          warningEmail.to,
          warningEmail.subject,
          warningEmail.body
        );
        result.emailSent = true;
      } catch (mailError) {
        console.error("Warning email failed: " + mailError);
        result.emailSent = false;
      }
    }

    return jsonOutput_(result);
  } catch (error) {
    console.error(error && error.stack ? error.stack : error);
    return jsonOutput_({
      ok: false,
      status: "ERROR",
      message: "Server error. Check Apps Script execution logs."
    });
  }
}

function processAttendanceScan_(ss, settings, uid, now, dateKey, timeZone) {
  const employee = findEmployee_(ss, uid);

  if (!employee) {
    recordUnknownUid_(ss, uid, now);
    return {
      ok: true,
      status: "UNKNOWN_CARD",
      message: "Ask admin to register card."
    };
  }

  const attendanceSheet = ss.getSheetByName("Attendance");
  const headers = headerMap_(attendanceSheet);
  const rowNumber = findAttendanceRow_(attendanceSheet, headers, uid, dateKey);

  if (!rowNumber) {
    const row = new Array(attendanceSheet.getLastColumn()).fill("");
    row[headers.UID - 1] = uid;
    row[headers.NAME - 1] = employee.name;
    row[headers.DATE - 1] = dateKey;
    row[headers["CHECK-IN"] - 1] = now;
    attendanceSheet.appendRow(row);

    return {
      ok: true,
      status: "CHECKED_IN",
      message: "Welcome " + shortName_(employee.name) + "."
    };
  }

  const rowValues = attendanceSheet
    .getRange(rowNumber, 1, 1, attendanceSheet.getLastColumn())
    .getValues()[0];

  const checkInValue = rowValues[headers["CHECK-IN"] - 1];
  const checkOutValue = rowValues[headers.CHECKOUT - 1];

  if (!(checkInValue instanceof Date) || isNaN(checkInValue.getTime())) {
    return {
      ok: false,
      status: "ATTENDANCE_ERROR",
      message: "Check-in record needs admin review."
    };
  }

  if (checkOutValue) {
    return {
      ok: true,
      status: "ALREADY_COMPLETED",
      message: "Attendance already complete."
    };
  }

  const workedMinutes = Math.max(0, (now.getTime() - checkInValue.getTime()) / 60000);
  const workedDays = (now.getTime() - checkInValue.getTime()) / 86400000;

  attendanceSheet.getRange(rowNumber, headers.CHECKOUT).setValue(now);
  attendanceSheet.getRange(rowNumber, headers["WORKED TIME"])
    .setValue(workedDays)
    .setNumberFormat("[h]:mm");

  const demoMode = String(settings.DEMO_MODE || "FALSE").toUpperCase() === "TRUE";
  const requiredMinutes = demoMode
    ? Math.max(0, Number(settings.DEMO_WORK_MINUTES || 0))
    : Math.max(0, Number(settings.MIN_WORK_MINUTES || 0));

  const emailEnabled = String(settings.EMAIL_ENABLED || "FALSE").toUpperCase() === "TRUE";
  const warningAddress = String(settings.WARNING_EMAIL || "").trim();
  let warningEmail = null;

  if (emailEnabled && warningAddress && requiredMinutes > 0 &&
      workedMinutes < requiredMinutes) {
    const workedText = formatDuration_(workedMinutes);
    const requiredText = formatDuration_(requiredMinutes);
    warningEmail = {
      to: warningAddress,
      subject: "RFID attendance: short work duration",
      body: [
        "The attendance system recorded a work duration below the configured requirement.",
        "",
        "Name: " + employee.name,
        "UID: " + uid,
        "Date: " + dateKey,
        "Check-in: " + Utilities.formatDate(checkInValue, timeZone, "HH:mm:ss"),
        "Check-out: " + Utilities.formatDate(now, timeZone, "HH:mm:ss"),
        "Worked: " + workedText,
        "Required: " + requiredText,
        "",
        "This is an automated school-project demonstration email."
      ].join("\n")
    };
  }

  return {
    ok: true,
    status: "CHECKED_OUT",
    message: "Worked " + formatDuration_(workedMinutes),
    workedMinutes: Math.round(workedMinutes),
    requiredMinutes: requiredMinutes,
    warningEmail: warningEmail
  };
}

function setupProjectSheets() {
  const props = PropertiesService.getScriptProperties();
  const spreadsheetId = props.getProperty("SPREADSHEET_ID");

  if (!spreadsheetId) {
    throw new Error("Add SPREADSHEET_ID in Project Settings > Script Properties first.");
  }

  const ss = SpreadsheetApp.openById(spreadsheetId);

  Object.keys(SHEET_HEADERS).forEach(function (sheetName) {
    let sheet = ss.getSheetByName(sheetName);
    if (!sheet) {
      sheet = ss.insertSheet(sheetName);
    }

    const width = Math.max(1, sheet.getLastColumn());
    const currentHeaders = sheet.getRange(1, 1, 1, width).getDisplayValues()[0]
      .map(function (value) { return String(value || "").trim().toUpperCase(); });
    const hasHeaders = currentHeaders.some(function (value) { return value !== ""; });

    if (!hasHeaders) {
      sheet.getRange(1, 1, 1, SHEET_HEADERS[sheetName].length)
        .setValues([SHEET_HEADERS[sheetName]]);
    } else {
      const missingHeaders = SHEET_HEADERS[sheetName].filter(function (header) {
        return currentHeaders.indexOf(header.toUpperCase()) < 0;
      });

      // Add missing columns at the end. Existing headings and data are not replaced.
      if (missingHeaders.length > 0) {
        const nextColumn = Math.max(sheet.getLastColumn(), 1) + 1;
        sheet.getRange(1, nextColumn, 1, missingHeaders.length)
          .setValues([missingHeaders]);
      }
    }

    sheet.setFrozenRows(1);
  });

  const settingsSheet = ss.getSheetByName("Setting");
  const existingSettings = {};
  if (settingsSheet.getLastRow() > 1) {
    settingsSheet.getRange(2, 1, settingsSheet.getLastRow() - 1, 2)
      .getValues()
      .forEach(function (row) {
        existingSettings[String(row[0] || "").trim()] = true;
      });
  }

  DEFAULT_SETTINGS.forEach(function (setting) {
    if (!existingSettings[setting[0]]) {
      settingsSheet.appendRow(setting);
    }
  });

  const attendanceSheet = ss.getSheetByName("Attendance");
  if (attendanceSheet.getLastRow() > 1) {
    const attendanceHeaders = headerMap_(attendanceSheet);
    attendanceSheet.getRange(
      2,
      attendanceHeaders["WORKED TIME"],
      attendanceSheet.getLastRow() - 1,
      1
    ).setNumberFormat("[h]:mm");
  }

  console.log("RFID attendance sheets are ready: " + ss.getName());
}

function testConfiguration() {
  const props = PropertiesService.getScriptProperties();
  const spreadsheetId = props.getProperty("SPREADSHEET_ID");
  const apiKey = props.getProperty("API_KEY");

  if (!spreadsheetId) throw new Error("SPREADSHEET_ID is missing.");
  if (!apiKey || apiKey.length < 16) throw new Error("API_KEY is missing or too short.");

  const ss = SpreadsheetApp.openById(spreadsheetId);
  console.log("Spreadsheet connected: " + ss.getName());
  console.log("API key configured: yes (value intentionally not logged).");
}

function readSettings_(ss) {
  const sheet = ss.getSheetByName("Setting");
  if (!sheet || sheet.getLastRow() < 2) return {};

  const rows = sheet.getRange(2, 1, sheet.getLastRow() - 1, 2).getDisplayValues();
  const settings = {};
  rows.forEach(function (row) {
    const key = String(row[0] || "").trim();
    if (key) settings[key] = String(row[1] || "").trim();
  });
  return settings;
}

function findEmployee_(ss, uid) {
  const sheet = ss.getSheetByName("Employee");
  if (!sheet || sheet.getLastRow() < 2) return null;

  const headers = headerMap_(sheet);
  const uidColumn = headers.UID;
  const nameColumn = headers.NAME;
  const values = sheet.getRange(2, 1, sheet.getLastRow() - 1, sheet.getLastColumn())
    .getDisplayValues();

  for (let i = 0; i < values.length; i++) {
    if (normalizeUid_(values[i][uidColumn - 1]) === uid) {
      return {
        name: String(values[i][nameColumn - 1] || "User").trim() || "User"
      };
    }
  }
  return null;
}

function recordUnknownUid_(ss, uid, now) {
  const sheet = ss.getSheetByName("New-User");
  const headers = headerMap_(sheet);
  const uidColumn = headers.UID;
  const values = sheet.getLastRow() > 1
    ? sheet.getRange(2, 1, sheet.getLastRow() - 1, sheet.getLastColumn()).getDisplayValues()
    : [];

  for (let i = 0; i < values.length; i++) {
    if (normalizeUid_(values[i][uidColumn - 1]) === uid) {
      sheet.getRange(i + 2, headers["LAST SEEN"]).setValue(now);
      const countCell = sheet.getRange(i + 2, headers["SCAN COUNT"]);
      countCell.setValue(Number(countCell.getValue() || 0) + 1);
      return;
    }
  }

  const row = new Array(sheet.getLastColumn()).fill("");
  row[headers.UID - 1] = uid;
  row[headers["FIRST SEEN"] - 1] = now;
  row[headers["LAST SEEN"] - 1] = now;
  row[headers["SCAN COUNT"] - 1] = 1;
  sheet.appendRow(row);
}

function findAttendanceRow_(sheet, headers, uid, dateKey) {
  if (sheet.getLastRow() < 2) return 0;

  const values = sheet.getRange(2, 1, sheet.getLastRow() - 1, sheet.getLastColumn())
    .getValues();

  for (let i = 0; i < values.length; i++) {
    const rowUid = normalizeUid_(values[i][headers.UID - 1]);
    const rowDate = String(values[i][headers.DATE - 1] || "").trim();
    if (rowUid === uid && rowDate === dateKey) {
      return i + 2;
    }
  }
  return 0;
}

function headerMap_(sheet) {
  if (!sheet || sheet.getLastColumn() < 1) {
    throw new Error("A required sheet or its header row is missing.");
  }

  const headers = sheet.getRange(1, 1, 1, sheet.getLastColumn())
    .getDisplayValues()[0];
  const map = {};
  headers.forEach(function (value, index) {
    const key = String(value || "").trim().toUpperCase();
    if (key) map[key] = index + 1;
  });

  const required = sheet.getName() === "Attendance"
    ? ["UID", "NAME", "DATE", "CHECK-IN", "CHECKOUT", "WORKED TIME"]
    : sheet.getName() === "Employee"
      ? ["UID", "NAME"]
      : sheet.getName() === "New-User"
        ? ["UID", "FIRST SEEN", "LAST SEEN", "SCAN COUNT"]
        : ["KEY", "VALUE"];

  required.forEach(function (key) {
    if (!map[key]) {
      throw new Error("Missing column '" + key + "' in sheet " + sheet.getName());
    }
  });

  return map;
}

function normalizeUid_(value) {
  const uid = String(value || "").replace(/[\s:-]/g, "").toUpperCase();
  return /^[0-9A-F]{8,20}$/.test(uid) ? uid : "";
}

function formatDuration_(minutes) {
  const totalMinutes = Math.max(0, Math.round(Number(minutes) || 0));
  const hours = Math.floor(totalMinutes / 60);
  const mins = totalMinutes % 60;
  return hours + "h " + mins + "m";
}

function shortName_(name) {
  const value = String(name || "User").trim();
  return value.length > 12 ? value.substring(0, 12) : value;
}

function jsonOutput_(data) {
  return ContentService
    .createTextOutput(JSON.stringify(data))
    .setMimeType(ContentService.MimeType.JSON);
}
