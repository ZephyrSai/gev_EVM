# GEV Modbus → ThingsBoard (ESP32)

Modular sketch for polling multiple Modbus meters on ESP32 (RS-485) and posting readings to ThingsBoard via HTTP. Meters and parameters are table-driven so you can enable only the meters needed per device.

## Files
- `GEV.ino` – main loop orchestrating poll → JSON → ThingsBoard (optional).
- `config.h` – Wi-Fi, Modbus pins/baud, poll intervals, logging and telemetry toggles.
- `meters_config.*` – full meter roster; set `enabled` per device or comment out entries.
- `meter_profiles.*` – register maps and Modbus function/endian per meter model.
- `modbus_utils.*` – Modbus client wrapper for the `ModbusRTU` 2.1.0 library.
- `meter_poller.*` – per-meter polling and JSON assembly.
- `telemetry.*` – Wi-Fi helpers and ThingsBoard HTTP POST.

## Quick setup
1. Edit `config.h`:
   - `kWifiSsid` / `kWifiPassword`
   - ThingsBoard `kThingsBoardHost`, `kThingsBoardPort`, `kThingsBoardToken`
   - Toggles: `kSendTelemetry`, `kPrintReadings`, `kVerboseSerial`
   - Timing: `kPollIntervalMs` (full scan) and `kInterMeterDelayMs` (between meters)
2. Trim `meters_config.cpp` for this firmware: set `enabled = true/false` per meter (or comment out).
3. Flash `GEV.ino` to the ESP32. Watch Serial for Modbus/HTTP logs.

## ThingsBoard payload shape
`{ "meters": { "<label>": { "model": "...", "slave_id": N, "values": { "<param_key>": number }, "errors": [] } }, "failed": [] }`

## Notes
- Modbus uses `Serial1` with 8E1 parity; pins/baud in `config.h`.
- The code is synchronous per meter read but uses short delays to keep the loop responsive.
- If a model’s registers differ, edit its entry in `meter_profiles.cpp`. DLTeren addresses are placeholders.
