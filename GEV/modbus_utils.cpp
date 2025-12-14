#include "modbus_utils.h"

#include <Arduino.h>

ModbusClient mb;
static uint16_t regBuf[2];

static float decodeFloat(uint16_t first, uint16_t second, RegisterEndianness endian) {
  uint32_t raw = (endian == RegisterEndianness::Big)
                     ? ((uint32_t)first << 16) | second
                     : ((uint32_t)second << 16) | first;
  float value;
  memcpy(&value, &raw, sizeof(value));
  return value;
}

static uint32_t decodeUint32(uint16_t first, uint16_t second, RegisterEndianness endian) {
  uint32_t raw = (endian == RegisterEndianness::Big)
                     ? ((uint32_t)first << 16) | second
                     : ((uint32_t)second << 16) | first;
  return raw;
}

void initModbus() {
  Serial1.begin(Config::kModbusBaud, SERIAL_8E1, Config::kRs485RxPin, Config::kRs485TxPin);
  mb.startModbusClient(1, Config::kModbusBaud, Serial1, false);  // Address overridden per request
  mb.setSerial(Serial1);
}

bool readRegisterValue(uint8_t slaveId,
                       uint16_t address,
                       RegisterFunction fn,
                       RegisterEndianness endian,
                       ValueType type,
                       double& out) {
  mb.setTarget(slaveId);

  int rc = -1;
  const uint32_t timeoutUs = Config::kModbusTimeoutMs * 1000UL;
  if (fn == RegisterFunction::Holding03) {
    rc = mb.ReadHoldingRegisters(address, 2, regBuf, timeoutUs, true);
  } else {
    rc = mb.ReadInputRegisters(address, 2, regBuf, timeoutUs, true);
  }

  if (rc != 0) {
    if (Config::kVerboseSerial) {
      Serial.print("Modbus read failed addr ");
      Serial.print(address);
      Serial.print(" rc=");
      Serial.println(rc);
    }
    return false;
  }

  if (type == ValueType::Float32) {
    out = decodeFloat(regBuf[0], regBuf[1], endian);
  } else {
    out = (double)decodeUint32(regBuf[0], regBuf[1], endian);
  }
  return true;
}
