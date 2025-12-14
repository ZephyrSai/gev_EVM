#pragma once

#include <Arduino.h>

struct MeterInstance {
  const char* model;
  int slaveId;         // -1 if unknown; skip until set
  const char* label;   // Friendly name/location
  bool enabled;
};

extern const MeterInstance kMeters[];
extern const size_t kMeterCount;
