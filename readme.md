# JSON Meter Serialization Library (Arduino / ESP32)

## Project Overview
This project implements an embedded-friendly JSON serialization library for smart-meter data.
The library converts structured meter data into a predefined JSON format suitable for gateway or backend interfaces.

The implementation focuses on:
- Clean software architecture
- Deterministic behavior
- Embedded-oriented memory handling
- Manual JSON serialization (no external JSON libraries)

Radio communication, w-M-Bus, OMS, encryption, and real meter interaction are intentionally out of scope.

---

## Platform & Development Environment
- **Platform:** ESP32
- **IDE:** Arduino IDE

**Justification:**  
ESP32 with Arduino IDE provides a fast embedded development workflow while still allowing low-level control over memory and data structures. The Arduino build system also supports mixed C/C++ modules, making it suitable for firmware-style library development.

---

## Programming Language
- **Language:** C++ (Arduino compatible)
- No dynamic memory allocation
- No external dependencies or JSON libraries

---

## Project Structure
Smart_Meter/
 Smart_Meter.ino # Example / demo application
 json_serializer.h # Public API and data models
 json_serializer.cpp # JSON serialization implementation
 README.md

 
---

## Data Model
The internal data model represents:

### Gateway-level metadata
- `gatewayId`
- `date` (YYYY-MM-DD)
- `deviceType`
- `interval_minutes`
- `total_readings`

### Measurement data
- Number of devices
- Per-device information:
  - Media type
  - Meter type
  - Device ID
  - Unit
  - One or more data points containing:
    - Timestamp
    - Meter timestamp
    - Total meter value
    - Status

All data is stored using fixed-size structures to ensure predictable memory usage.

---

## Public API
```c
JsonStatus serialize_to_json(
    const GatewayData *input,
    char *output,
    size_t output_size
);
## json output
[
  {
    "gatewayId": "gateway_1234",
    "date": "2026-01-08",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "2026-01-08 18:00",
              "meter_datetime": "2026-01-08 18:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]
