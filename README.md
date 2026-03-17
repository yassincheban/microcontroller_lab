# Mikrocontroller - Embedded and IoT Lab

## Overview
Personal embedded/IoT lab and reference implementations. Designed to be
portfolio-ready while staying student-friendly and easy to reuse.

## Modules
- `STM32/` - peripheral drivers and TFT UI examples
- `ESP32/` - sensor readout, OLED rendering, and IMU interaction
- `ESP32 & Raspberry PI/` - MQTT telemetry pipeline with time-series storage

## How to use
1. Pick a module folder.
2. Read the module README.
3. Configure secrets locally.
4. Build, flash, and run on hardware.

## Configuration
Secrets are kept local or environment-based:
- `ESP32 & Raspberry PI/include/secrets.example.h` -> copy to `secrets.h` (gitignored)
- `ESP32 & Raspberry PI/pi/.env.example` -> export env vars for the Pi script
- Optional: PlatformIO `build_flags` in `ESP32 & Raspberry PI/platformio.ini`

## Verification
- Serial monitor: confirm init logs and expected runtime output.
- MQTT: `mosquitto_sub -h <broker-host> -t tempMonitoring`
- Storage/visualization: confirm data arrives in your InfluxDB/Grafana setup.

## Repo structure
```
.
├── STM32/
├── ESP32/
└── ESP32 & Raspberry PI/
```