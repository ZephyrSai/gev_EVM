#include "telemetry.h"

#include <HTTPClient.h>
#include <WiFi.h>
#include "config.h"

static const uint8_t kMaxWifiRetries = 5;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(Config::kWifiSsid, Config::kWifiPassword);

  uint8_t attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < kMaxWifiRetries) {
    delay(500);
    attempts++;
    if (Config::kVerboseSerial) {
      Serial.print(".");
    }
  }
  if (Config::kVerboseSerial) {
    Serial.println();
    Serial.println(WiFi.status() == WL_CONNECTED ? "WiFi connected" : "WiFi not connected");
  }
}

void maintainWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }
  WiFi.disconnect();
  WiFi.begin(Config::kWifiSsid, Config::kWifiPassword);
  uint8_t attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < kMaxWifiRetries) {
    delay(400);
    attempts++;
  }
}

static String buildTelemetryUrl() {
  String url = "http://";
  url += Config::kThingsBoardHost;
  if (Config::kThingsBoardPort != 80) {
    url += ":";
    url += String(Config::kThingsBoardPort);
  }
  url += "/api/v1/";
  url += Config::kThingsBoardToken;
  url += "/telemetry";
  return url;
}

bool sendTelemetry(const JsonDocument& doc) {
  if (WiFi.status() != WL_CONNECTED) {
    if (Config::kVerboseSerial) {
      Serial.println("Skipping ThingsBoard post: WiFi disconnected");
    }
    return false;
  }

  WiFiClient client;
  HTTPClient http;
  String url = buildTelemetryUrl();
  if (!http.begin(client, url)) {
    if (Config::kVerboseSerial) {
      Serial.println("Unable to prepare HTTP connection");
    }
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);

  String payload;
  serializeJson(doc, payload);

  int code = http.POST(payload);
  if (Config::kVerboseSerial) {
    Serial.print("POST ");
    Serial.print(url);
    Serial.print(" -> ");
    Serial.println(code);
  }

  http.end();
  return code >= 200 && code < 300;
}
