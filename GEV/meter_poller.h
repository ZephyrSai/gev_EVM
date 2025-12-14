#pragma once

#include <ArduinoJson.h>
#include "meters_config.h"

// Rough upper bound for telemetry payload size; adjust if you add/remove many meters or parameters.
constexpr size_t kTelemetryCapacity = 64000;

bool pollMeter(const MeterInstance& meter, JsonObject meterJson);
String sanitizeKey(const char* name);
