#include "firebase.h"

#include <HTTPClient.h>
#include <WiFi.h>

#include "Config.h"

bool connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > WIFI_TIMEOUT_MS) {
      Serial.println("\n❌ WiFi connection timed out. Running offline.");
      return false;
    }
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connected to WiFi!");
  return true;
}

bool getPowerStatus() {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  http.begin(FIREBASE_POWER_URL);

  bool powerOn = false;
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();
    response.trim();
    powerOn = (response == "true");
  }

  http.end();  // Always free the connection
  return powerOn;
}

void sendSensorData(float ultrasonic, float ir) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ WiFi disconnected!");
    return;
  }

  HTTPClient http;
  http.begin(FIREBASE_SENSOR_URL);
  http.addHeader("Content-Type", "application/json");

  String payload = "{";
  payload += "\"ultrasonic\": " + String(ultrasonic, 2) + ",";
  payload += "\"ir\": " + String(ir, 2) + ",";
  payload += "\"timestamp\": " + String(millis());
  payload += "}";

  Serial.println("📡 Sending sensor data:");
  Serial.println(payload);

  int httpCode = http.PUT(payload);
  if (httpCode > 0) {
    Serial.print("✅ Firebase response: ");
    Serial.println(httpCode);
  } else {
    Serial.print("❌ Send failed: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
}
