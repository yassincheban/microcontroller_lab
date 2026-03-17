# ESP32 + Raspberry Pi - MQTT Telemetry Pipeline

**IoT · MQTT · JSON · InfluxDB · Grafana**  
**IDE: VS Code (PlatformIO)**

## Overview
This module builds a complete telemetry chain: ESP32 publishes JSON to MQTT,
Raspberry Pi subscribes and writes to InfluxDB, and Grafana visualizes the data.

## What's included
- ESP32 firmware that samples BME280 and MPU9250 sensors
- JSON publish to the `tempMonitoring` topic every ~6 seconds
- Python subscriber that stores measurements in InfluxDB

## Build and run
### ESP32
1. Open the folder in VS Code with PlatformIO installed.
2. Configure secrets (see below).
3. Build and upload to the ESP32.
4. Open the Serial Monitor to confirm startup logs.

### Raspberry Pi
1. Export InfluxDB environment variables.
2. Run the subscriber script:
   - `python pi/mqtt_inf_py_template_v9_07.py`

## Configuration
### ESP32 (choose one)
1) `include/secrets.h` (gitignored)
   - Copy `include/secrets.example.h` and fill in values.
2) PlatformIO build flags in `platformio.ini`
   - Define `WIFI_SSID`, `WIFI_PASSWORD`, `MQTT_HOST`, `MQTT_CLIENT_ID`, etc.

### Raspberry Pi
Set environment variables (see `pi/.env.example`):
```
export INFLUX_URL=http://<influx-host>:8086
export INFLUX_TOKEN=<influx-token>
export INFLUX_ORG=<influx-org>
export INFLUX_BUCKET=<influx-bucket>
```

## Verification
- Serial monitor: confirm sensor init logs and `Publish:` lines.
- MQTT: `mosquitto_sub -h <broker-host> -t tempMonitoring`
- InfluxDB: confirm measurements/fields are written.
- Grafana: build a panel using the InfluxDB data source.

## Expected JSON payload (example)
```json
{
  "device": "esp32-01",
  "temperature": 22.42,
  "humidity": 43.50,
  "pressure": 1013.30,
  "accel": { "x": 0.23, "y": 1.04 },
  "gyro":  { "x": 10.23, "y": 5.86, "z": 0.54 }
}
```

## Project structure
```
ESP32 & Raspberry PI/
├── src/main.cpp
├── include/secrets.example.h
├── platformio.ini
├── pi/mqtt_inf_py_template_v9_07.py
├── pi/.env.example
└── README.md
```
