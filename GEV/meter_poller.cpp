#include "meter_poller.h"

#include <Arduino.h>
#include "config.h"
#include "meter_profiles.h"
#include "modbus_utils.h"

String sanitizeKey(const char* name) {
  String key = name ? String(name) : String("param");
  key.toLowerCase();
  key.replace(" ", "_");
  key.replace("/", "_");
  key.replace("-", "_");
  key.replace("[", "");
  key.replace("]", "");
  key.replace("(", "");
  key.replace(")", "");
  key.replace(".", "_");
  while (key.indexOf("__") != -1) {
    key.replace("__", "_");
  }
  return key;
}

bool pollMeter(const MeterInstance& meter, JsonObject meterJson) {
  meterJson["label"] = meter.label;
  meterJson["model"] = meter.model;
  meterJson["slave_id"] = meter.slaveId;

  if (!meter.enabled) {
    meterJson["skipped"] = true;
    return false;
  }

  if (meter.slaveId < 0) {
    meterJson["error"] = "missing-slave-id";
    return false;
  }

  const MeterProfile* profile = findProfile(meter.model);
  if (!profile) {
    meterJson["error"] = "unsupported-model";
    return false;
  }

  if (profile->paramCount == 0 || profile->params == nullptr) {
    meterJson["error"] = "no-params-configured";
    return false;
  }

  JsonObject values = meterJson["values"].to<JsonObject>();
  JsonArray errors = meterJson["errors"].to<JsonArray>();
  bool anySuccess = false;

  for (size_t i = 0; i < profile->paramCount; ++i) {
    const ModbusParam& param = profile->params[i];
    double reading = NAN;
    bool ok = readRegisterValue((uint8_t)meter.slaveId, param.address, profile->functionCode,
                                profile->endianness, param.type, reading);

    if (ok && !isnan(reading)) {
      anySuccess = true;
      const String key = sanitizeKey(param.name);
      values[key] = reading;

      if (Config::kPrintReadings) {
        Serial.print("[");
        Serial.print(meter.label);
        Serial.print("] ");
        Serial.print(param.name);
        Serial.print(" = ");
        Serial.println(reading, 4);
      }
    } else {
      errors.add(param.name);
    }
    delay(1);
    yield();
  }

  return anySuccess;
}
