# STM32 - Inputs and ADC Starter
**GPIO · Timer Interrupts · ADC · TFT Output**

## Overview
This module demonstrates three embedded fundamentals in one STM32 project:
keypad scanning, rotary encoder decoding, and ADC sampling with TFT output.

## Peripherals and techniques
- 4x4 matrix keypad scanning with a lookup table
- TIM16 periodic interrupt (100 us) for fast sampling
- 12-bit ADC sampling with a conversion-complete callback
- TFT rendering for real-time feedback

## Architecture
- ISR handles time-critical sampling.
- Main loop handles formatting and display updates.

## Build and flash
1. Open STM32CubeIDE.
2. Import the project using the local `.ioc` file.
3. Build and flash to your STM32 target.

## Where to look in code
- `Core/Src/main.c` for ISR + main-loop structure
- `Lcd/` for TFT rendering helpers