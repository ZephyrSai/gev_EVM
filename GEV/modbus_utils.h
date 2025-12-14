#pragma once

#include <ModbusRTU.h>
#include "config.h"

enum class RegisterEndianness : uint8_t { Little, Big };
enum class RegisterFunction : uint8_t { Holding03, Input04 };
enum class ValueType : uint8_t { Float32, Uint32 };

struct ModbusParam {
  uint16_t address;
  const char* name;
  ValueType type;
};

struct MeterProfile {
  const char* model;
  const ModbusParam* params;
  size_t paramCount;
  RegisterFunction functionCode;
  RegisterEndianness endianness;
};

class ModbusClient : public ModbusRTUClient {
 public:
  void setSerial(HardwareSerial& serial) { defaultSerialCtx.serial = &serial; }
  void setTarget(uint8_t address) { deviceAddress = address; }
};

extern ModbusClient mb;

void initModbus();
bool readRegisterValue(uint8_t slaveId,
                       uint16_t address,
                       RegisterFunction fn,
                       RegisterEndianness endian,
                       ValueType type,
                       double& out);
