#pragma once

#include <ArduinoJson.h>

void initWiFi();
void maintainWiFi();
bool sendTelemetry(const JsonDocument& doc);
