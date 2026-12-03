#pragma once

// Copy this file to config.h in the same sketch folder.
// Fill in your own values. config.h is ignored by Git and must not be committed.

// Wi-Fi network used at school.
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// Apps Script deployed Web App URL ending in /exec.
#define APPS_SCRIPT_URL "https://script.google.com/macros/s/DEPLOYMENT_ID/exec"

// Must match the API_KEY Script Property in Apps Script.
// Use a long random value. Do not share it or commit config.h.
#define API_KEY "CHANGE_ME_TO_A_RANDOM_SECRET_AT_LEAST_16_CHARS"

#define DEVICE_NAME "SCHOOL-RFID-01"

// Default pin map assumes a NodeMCU / Wemos-style ESP8266 board.
// Confirm the real board labels before connecting any wires.
#define RFID_SS_PIN D8
#define RFID_RST_PIN D0

// I2C LCD default pins on NodeMCU-style boards.
#define LCD_SDA_PIN D2
#define LCD_SCL_PIN D1
#define LCD_I2C_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

// Buzzer is assumed to be a small piezo buzzer suitable for a GPIO signal.
// Set to 0 to disable buzzer code while diagnosing other parts.
#define BUZZER_ENABLED 1
#define BUZZER_PIN D4

// Suppress rapid duplicate local scans.
#define LOCAL_SCAN_COOLDOWN_MS 2500UL

// HTTP request timeout.
#define API_TIMEOUT_MS 15000
