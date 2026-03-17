# STM32 - BME280 Sensor Driver

**I2C Communication · Sensor Configuration · Calibration Data · TFT Output**

## Overview
This module implements a full BME280 driver on STM32 and renders temperature,
pressure, and humidity on the TFT. It focuses on register-level I2C access,
calibration handling, and clean data formatting.

## What it demonstrates
- I2C read/write via `HAL_I2C_Mem_Read/Write`
- Sensor configuration (oversampling, filter, mode)
- Factory calibration data parsing
- Raw-to-engineering-unit conversion
- TFT output with error reporting

## Recommended sensor configuration
| Parameter                | Setting     |
| ------------------------ | ----------- |
| Humidity oversampling    | x2          |
| Temperature oversampling | x2          |
| Pressure oversampling    | x16         |
| Operating mode           | Normal mode |
| Standby time             | 0.5 ms      |
| Filter coefficient       | 16          |
| SPI                      | Disabled    |
| Interface                | I2C         |

## Main loop flow
1. Initialize display and timers.
2. Initialize BME280 over I2C.
3. Load calibration data once.
4. Poll measurements every ~120 ms.
5. Render values on the TFT and show error status if needed.

## Where to look in code
- `bme280.c` for register-level driver logic
- `Core/Src/main.c` for update timing and TFT rendering