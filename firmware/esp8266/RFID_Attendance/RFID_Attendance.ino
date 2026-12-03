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
#error "Set RFID_SS_PIN in config.h."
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
unsigned long lastReaderRetryAt = 0;
unsigned long lastCardScanAt = 0;
String lastCardUid;
bool waitingForCardRemoval = false;
bool readerReady = false;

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

void showReadyScreen() {
  if (WiFi.status() == WL_CONNECTED) {
    showMessage("ATTENDANCE HUB", "Tap your card");
  } else {
    showMessage("NETWORK OFFLINE", "Tap to reconnect");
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
  beep(600, 180);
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

bool connectToWifi(bool showUi) {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  if (showUi) {
    showMessage("CONNECTING WIFI", "Please wait...");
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
      showMessage("WIFI CONNECTED", "System is ready");
      delay(800);
    }
    return true;
  }

  Serial.println(F("WiFi connection failed."));
  if (showUi) {
    showMessage("WIFI UNAVAILABLE", "Check network");
    errorBeep();
  }
  return false;
}

bool initializeReader() {
  rfid.PCD_Init();
  delay(50);

  const byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print(F("RC522 version: 0x"));
  Serial.println(version, HEX);

  readerReady = version != 0x00 && version != 0xFF;
  lastReaderRetryAt = millis();

  if (readerReady) {
    showMessage("READER CONNECTED", "RFID is ready");
    delay(700);
    return true;
  }

  showMessage("READER NOT FOUND", "Check RC522 wires");
  Serial.println(F("RC522 did not respond."));
  return false;
}

void showApiResult(const String &status, const String &message) {
  String title = "REQUEST FAILED";
  String detail = message;

  if (status == "CHECKED_IN") {
    title = "CHECK-IN SAVED";
    successBeep();
  } else if (status == "CHECKED_OUT") {
    title = "CHECK-OUT SAVED";
    successBeep();
  } else if (status == "UNKNOWN_CARD") {
    title = "CARD NOT FOUND";
    errorBeep();
  } else if (status == "ALREADY_COMPLETED") {
    title = "DAY COMPLETED";
    detail = "Already marked";
    errorBeep();
  } else if (status == "DUPLICATE_SCAN") {
    title = "PLEASE WAIT";
    detail = "Then tap again";
    errorBeep();
  } else if (status == "BUSY") {
    title = "SYSTEM BUSY";
    detail = "Please try again";
    errorBeep();
  } else if (status == "UNAUTHORIZED") {
    title = "DEVICE BLOCKED";
    detail = "Check API key";
    errorBeep();
  } else if (status == "INVALID_UID") {
    title = "INVALID CARD";
    detail = "Try another card";
    errorBeep();
  } else if (status == "ATTENDANCE_ERROR") {
    title = "RECORD ISSUE";
    detail = "Ask admin to check";
    errorBeep();
  } else {
    errorBeep();
  }

  showMessage(title, detail);
  delay(1800);
  showReadyScreen();
}

bool postUidToBackend(const String &uid) {
  if (WiFi.status() != WL_CONNECTED && !connectToWifi(true)) {
    showMessage("NETWORK OFFLINE", "Try again shortly");
    return false;
  }

  showMessage("CARD DETECTED", "Connecting...");
  Serial.print(F("Sending UID: "));
  Serial.println(uid);

  BearSSL::WiFiClientSecure secureClient;
  secureClient.setInsecure();
  secureClient.setTimeout(API_TIMEOUT_MS);

  HTTPClient http;
  http.setTimeout(API_TIMEOUT_MS);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);

  if (!http.begin(secureClient, APPS_SCRIPT_URL)) {
    Serial.println(F("HTTPS connection could not start."));
    showMessage("SERVER UNAVAILABLE", "Check deployment");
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
    showMessage("NETWORK ERROR", "Please try again");
    errorBeep();
    return false;
  }

  JsonDocument response;
  const DeserializationError jsonError = deserializeJson(response, responseBody);

  if (jsonError) {
    showMessage("INVALID RESPONSE", "Check Apps Script");
    errorBeep();
    return false;
  }

  const String status = response["status"] | "ERROR";
  const String message = response["message"] | "Please try again";
  showApiResult(status, message);

  return (response["ok"] | false);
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
  showMessage("ATTENDANCE HUB", "Starting system");

  Serial.println();
  Serial.println(F("RFID Attendance Hub"));
  Serial.println(F("ESP8266 startup"));

  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);

  SPI.begin();
  initializeReader();

  if (!isConfigurationReady()) {
    showMessage("SETUP REQUIRED", "Edit config.h");
    Serial.println(F("Configuration is incomplete."));
    return;
  }

  if (connectToWifi(true)) {
    showReadyScreen();
  } else {
    showMessage("NETWORK OFFLINE", "Tap to reconnect");
  }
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
    if (WiFi.status() == WL_CONNECTED) {
      showReadyScreen();
    }
  }

  if (!readerReady) {
    if (millis() - lastReaderRetryAt >= 5000UL) {
      initializeReader();
    }
    delay(50);
    return;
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
    showMessage("PLEASE WAIT", "Tap again shortly");
    errorBeep();
    delay(500);
    showReadyScreen();
  } else {
    lastCardUid = uid;
    lastCardScanAt = now;
    postUidToBackend(uid);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  waitingForCardRemoval = true;
}
