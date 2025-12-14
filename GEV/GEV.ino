#include <Arduino.h>
#include <ArduinoJson.h>

#include "config.h"
#include "meter_poller.h"
#include "meters_config.h"
#include "modbus_utils.h"
#include "telemetry.h"

static uint32_t lastPollMs = 0;

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("GEV automation Modbus -> ThingsBoard bridge");

  initWiFi();
  initModbus();

  if (Config::kVerboseSerial) {
    Serial.print("Meters configured: ");
    Serial.println(kMeterCount);
  }
}

void loop() {
  maintainWiFi();

  const uint32_t now = millis();
  if (now - lastPollMs < Config::kPollIntervalMs) {
    delay(1);
    return;
  }
  lastPollMs = now;

  DynamicJsonDocument telemetry(kTelemetryCapacity);
  JsonObject metersJson = telemetry["meters"].to<JsonObject>();
  JsonArray failedJson = telemetry["failed"].to<JsonArray>();
  size_t successCount = 0;

  for (size_t i = 0; i < kMeterCount; ++i) {
    const MeterInstance& meter = kMeters[i];
    JsonObject meterObj = metersJson[meter.label].to<JsonObject>();

    if (!meter.enabled) {
      meterObj["skipped"] = true;
      continue;
    }

    bool ok = pollMeter(meter, meterObj);
    if (!ok) {
      failedJson.add(meter.label);
    } else {
      successCount++;
    }
    delay(Config::kInterMeterDelayMs);
  }

  if (Config::kSendTelemetry) {
    if (!sendTelemetry(telemetry)) {
      if (Config::kVerboseSerial) {
        Serial.println("Telemetry post failed");
      }
    } else if (Config::kVerboseSerial) {
      Serial.print("Telemetry sent. Success meters: ");
      Serial.print(successCount);
      Serial.print("/");
      Serial.println(kMeterCount);
    }
  } else if (Config::kVerboseSerial) {
    Serial.println("Telemetry disabled; skipping ThingsBoard POST");
  }
}
