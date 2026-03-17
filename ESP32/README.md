# ESP32 - Sensors, OLED, and IMU Motion

**IDE: VS Code (PlatformIO)**  
**I2C Sensors · OLED Display · IMU Processing · Physics Simulation**

## Overview
This module is a single PlatformIO project that combines environmental sensing
and IMU-based interaction on an ESP32. It demonstrates multi-sensor I2C usage,
graphics rendering, and tilt-driven mode switching.

## What's included
- BME280 readout rendered on a SH1106 128x64 OLED using U8g2
- MPU9250 IMU sampling (accel, gyro, optional magnetometer)
- Simple physics simulation for a rolling ball
- Gesture-style mode switching based on tilt thresholds

## Build and run
1. Open the folder in VS Code with PlatformIO installed.
2. Update `platformio.ini` with the correct `upload_port`.
3. Build and upload to the ESP32.
4. Use the Serial Monitor for logs.

## Configuration
- Libraries and board settings are defined in `platformio.ini`.
- No secrets are required for this module.

## Verification
- OLED shows BME280 readings and IMU data.
- Tilt the board to switch between display modes.
- Serial output reflects sensor initialization and updates.

## Project structure
- `src/main.cpp` contains the combined sensor/UI logic.
- `platformio.ini` declares platform, board, and library dependencies.