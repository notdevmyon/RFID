/*
 * RFID Attendance System — ESP8266 firmware
 * Target: ESP8266 Arduino core, NodeMCU-style pin labels by default.
 *
 * IMPORTANT:
 * - Copy config.example.h to config.h and fill in your own values.
 * - config.h is ignored by Git and must never be committed.
 * - Verify the physical board and wiring before powering the circuit.
 * - RC522 must use 3.3V. Never connect its VCC to 5V.
 * - HTTPS certificate verification is disabled for the initial Apps Script
 *   demo integration. Use a trusted network and do not reuse this setup for
 *   sensitive data until certificate validation is configured.
 */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266HTTPClient.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

#include "config.h"

#ifndef WIFI_SSID
#error "Create config.h from config.example.h and set WIFI_SSID."
#endif

#ifndef WIFI_PASSWORD
#error "Set WIFI_PASSWORD in config.h."
#endif

#ifndef APPS_SCRIPT_URL
#error "Set APPS_SCRIPT_URL in config.h."
#endif

#ifndef API_KEY
#error "Set API_KEY in config.h."
#endif

#ifndef RFID_SS_PIN
#error "Set the pin values in config.h for your ESP8266 board."
#endif

#ifndef RFID_RST_PIN
#error "Set RFID_RST_PIN in config.h."
#endif

#ifndef LCD_SDA_PIN
#error "Set LCD_SDA_PIN in config.h."
#endif

#ifndef LCD_SCL_PIN
#error "Set LCD_SCL_PIN in config.h."
#endif

#ifndef BUZZER_PIN
#error "Set BUZZER_PIN in config.h."
#endif

#ifndef LCD_I2C_ADDRESS
#define LCD_I2C_ADDRESS 0x27
#endif

#ifndef LCD_COLUMNS
#define LCD_COLUMNS 16
#endif

#ifndef LCD_ROWS
#define LCD_ROWS 2
#endif

#ifndef DEVICE_NAME
#define DEVICE_NAME "RFID-ATTENDANCE"
#endif

#ifndef BUZZER_ENABLED
#define BUZZER_ENABLED 1
#endif

#ifndef LOCAL_SCAN_COOLDOWN_MS
#define LOCAL_SCAN_COOLDOWN_MS 2500UL
#endif

#ifndef WIFI_CONNECT_TIMEOUT_MS
#define WIFI_CONNECT_TIMEOUT_MS 20000UL
#endif

#ifndef API_TIMEOUT_MS
#define API_TIMEOUT_MS 15000
#endif

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, LCD_COLUMNS, LCD_ROWS);

unsigned long lastWifiAttempt = 0;
unsigned long lastCardScanAt = 0;
String lastCardUid;
bool waitingForCardRemoval = false;

void printLcdLine(uint8_t row, const String &message) {
  lcd.setCursor(0, row);
  String line = message;
  if (line.length() > LCD_COLUMNS) {
    line.remove(LCD_COLUMNS);
  }
  lcd.print(line);
  for (uint8_t i = line.length(); i < LCD_COLUMNS; i++) {
    lcd.print(' ');
  }
}

void showMessage(const String &line1, const String &line2) {
  lcd.clear();
  printLcdLine(0, line1);
  if (LCD_ROWS > 1) {
    printLcdLine(1, line2);
  }
}

void beep(uint16_t frequency = 2000, uint16_t durationMs = 100) {
#if BUZZER_ENABLED
  tone(BUZZER_PIN, frequency, durationMs);
  delay(durationMs + 10);
  noTone(BUZZER_PIN);
#else
  (void)frequency;
  (void)durationMs;
#endif
}

void successBeep() {
  beep(2200, 90);
}

void errorBeep() {
  beep(500, 250);
}

String getUidString() {
  String uid;
  uid.reserve(rfid.uid.size * 2);

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += '0';
    }
    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();
  return uid;
}

bool connectToWifi(bool showUi) {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  if (showUi) {
    showMessage("Connecting WiFi", "Please wait...");
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - startedAt < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
    yield();
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(F("WiFi connected. IP: "));
    Serial.println(WiFi.localIP());
    if (showUi) {
      showMessage("WiFi connected", WiFi.localIP().toString());
      delay(900);
    }
    return true;
  }

  Serial.println(F("WiFi connection failed."));
  if (showUi) {
    showMessage("WiFi unavailable", "Check settings");
    errorBeep();
  }
  return false;
}

bool isConfigurationReady() {
  const String ssid = WIFI_SSID;
  const String password = WIFI_PASSWORD;
  const String endpoint = APPS_SCRIPT_URL;
  const String key = API_KEY;

  return ssid.length() > 0 &&
         password.length() > 0 &&
         endpoint.startsWith("https://") &&
         endpoint.indexOf("DEPLOYMENT_ID") < 0 &&
         key.length() >= 16 &&
         key.indexOf("CHANGE_ME") < 0;
}

bool postUidToBackend(const String &uid) {
  if (WiFi.status() != WL_CONNECTED && !connectToWifi(true)) {
    return false;
  }

  showMessage("Card: " + uid, "Sending...");
  Serial.print(F("Sending UID: "));
  Serial.println(uid);

  BearSSL::WiFiClientSecure secureClient;

  // Initial school-demo convenience. This encrypts the connection but does
  // not authenticate Google's TLS certificate. Replace with CA validation
  // before using real personal or attendance data.
  secureClient.setInsecure();
  secureClient.setTimeout(API_TIMEOUT_MS / 1000);

  HTTPClient http;
  http.setTimeout(API_TIMEOUT_MS);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  if (!http.begin(secureClient, APPS_SCRIPT_URL)) {
    Serial.println(F("HTTP begin failed."));
    showMessage("Server error", "Cannot start HTTPS");
    errorBeep();
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  JsonDocument request;
  request["apiKey"] = API_KEY;
  request["uid"] = uid;
  request["deviceId"] = DEVICE_NAME;
  request["action"] = "scan";

  String requestBody;
  serializeJson(request, requestBody);

  const int httpCode = http.POST(requestBody);
  const String responseBody = http.getString();
  http.end();

  Serial.print(F("HTTP status: "));
  Serial.println(httpCode);
  Serial.print(F("API response: "));
  Serial.println(responseBody);

  if (httpCode <= 0) {
    showMessage("Network error", "Try again");
    errorBeep();
    return false;
  }

  JsonDocument response;
  const DeserializationError jsonError = deserializeJson(response, responseBody);

  if (jsonError) {
    showMessage("Invalid response", "Check Apps Script");
    errorBeep();
    return false;
  }

  const String status = response["status"] | "ERROR";
  const String message = response["message"] | "Request failed";

  showMessage(status, message);
  if (status == "CHECKED_IN" || status == "CHECKED_OUT" ||
      status == "UNKNOWN_CARD" || status == "ALREADY_COMPLETED") {
    if (status == "UNKNOWN_CARD" || status == "ALREADY_COMPLETED") {
      errorBeep();
    } else {
      successBeep();
    }
  } else {
    errorBeep();
  }

  delay(1800);
  showMessage("Ready to scan", "Tap your card");
  return status != "ERROR" && status != "UNAUTHORIZED";
}

void setup() {
  Serial.begin(115200);
  delay(150);

#if BUZZER_ENABLED
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);
#endif

  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();
  showMessage("RFID Attendance", "Starting...");

  Serial.println();
  Serial.println(F("RFID Attendance System"));
  Serial.println(F("ESP8266 startup"));

  SPI.begin();
  rfid.PCD_Init();
  delay(50);

  byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print(F("RC522 version register: 0x"));
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF) {
    showMessage("RC522 not found", "Check SPI wires");
    Serial.println(F("WARNING: RC522 did not respond. Check wiring and 3.3V power."));
    errorBeep();
  } else {
    showMessage("RC522 detected", "Starting WiFi...");
    delay(700);
  }

  if (!isConfigurationReady()) {
    showMessage("Setup required", "Edit config.h");
    Serial.println(F("Configuration is incomplete. Copy config.example.h to config.h."));
    return;
  }

  connectToWifi(true);
  showMessage("Ready to scan", "Tap your card");
}

void loop() {
  if (!isConfigurationReady()) {
    delay(1000);
    return;
  }

  if (WiFi.status() != WL_CONNECTED &&
      millis() - lastWifiAttempt >= 10000UL) {
    lastWifiAttempt = millis();
    connectToWifi(false);
  }

  if (waitingForCardRemoval) {
    if (!rfid.PICC_IsNewCardPresent()) {
      waitingForCardRemoval = false;
    }
    delay(30);
    return;
  }

  if (!rfid.PICC_IsNewCardPresent()) {
    delay(30);
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    delay(30);
    return;
  }

  const String uid = getUidString();
  const unsigned long now = millis();

  if (uid.length() == 0) {
    errorBeep();
  } else if (uid == lastCardUid &&
             now - lastCardScanAt < LOCAL_SCAN_COOLDOWN_MS) {
    Serial.println(F("Local duplicate scan ignored."));
  } else {
    lastCardUid = uid;
    lastCardScanAt = now;
    postUidToBackend(uid);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  waitingForCardRemoval = true;
}
