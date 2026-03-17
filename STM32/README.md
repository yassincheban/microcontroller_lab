# STM32 - Peripherals and TFT UI

## Overview
This folder contains STM32 reference modules built with STM32CubeIDE. The focus
is on clean peripheral drivers, a responsive TFT UI, and a clear separation of
fast ISR sampling and main-loop UI logic.

## What's included
- `tasks 1-3/`: keypad scanning, rotary encoder decoding, ADC sampling, TFT output
- `task 4/`: XPT2046 touch input, gesture handling, on-screen interaction
- `task 5/`: BME280 I2C driver, calibration handling, TFT display

## Architecture highlights
- ISR handles time-critical sampling.
- Main loop handles formatting, UI drawing, and state updates.

## Hardware assumptions
- STM32G4 series target (CubeIDE projects provided)
- TFT display (480x320)
- XPT2046 touch controller
- BME280 environmental sensor
- Keypad, rotary encoder, potentiometer

## Build and run
1. Open STM32CubeIDE.
2. Use the `.ioc` file in the module folder to import pinout/peripheral setup:
   - File -> Open Project from File System
   - Or: New -> STM32 Project from Existing .ioc File
3. Build and flash to your board.

## Verification
- Keypad/encoder/ADC: TFT updates reflect inputs in real time.
- Touchpad UI: ball movement follows finger motion and color toggles on double tap.
- BME280: temperature/pressure/humidity values refresh on the TFT.

## Folder structure
```
STM32/
├── tasks 1-3/
├── task 4/
├── task 5/
└── README.md
```
