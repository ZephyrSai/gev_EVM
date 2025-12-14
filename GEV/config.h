#pragma once

#include <Arduino.h>

namespace Config {

// Wi-Fi credentials
constexpr const char kWifiSsid[] = "YOUR_WIFI_SSID";
constexpr const char kWifiPassword[] = "YOUR_WIFI_PASSWORD";

// ThingsBoard HTTP endpoint (placeholder values)
constexpr const char kThingsBoardHost[] = "192.168.0.100";      // Replace with ThingsBoard IP/DNS
constexpr uint16_t kThingsBoardPort = 8080;                     // Replace if different
constexpr const char kThingsBoardToken[] = "PUT_DEVICE_TOKEN";  // Replace with device access token

// Modbus / RS485 settings
constexpr uint8_t kRs485RxPin = 17;
constexpr uint8_t kRs485TxPin = 18;
constexpr uint32_t kModbusBaud = 9600;
constexpr uint32_t kModbusTimeoutMs = 2000;

// Polling / telemetry settings
constexpr uint32_t kPollIntervalMs = 5000;  // Time between full meter scans
constexpr uint32_t kInterMeterDelayMs = 5;  // Time between consecutive meter polls
constexpr bool kVerboseSerial = true;       // Set false to reduce logging noise
constexpr bool kPrintReadings = true;       // Print each reading to Serial
constexpr bool kSendTelemetry = true;       // Disable to skip posting to ThingsBoard

}  // namespace Config
