# STM32 - Touchpad UI Demo

**Touch Input · Gesture Tracking · UI Interaction**

## Overview
This module implements a virtual touchpad on the TFT display. A ball moves across
the screen based on finger movement inside the touchpad area, with a simple
double-click gesture for color toggle.

## What it demonstrates
- XPT2046 touch controller readout
- Touch vs no-touch state handling
- Relative movement tracking (delta-based motion)
- Gesture detection (double-click)
- Efficient TFT drawing routines

## Touch processing flow
1. A TIM16 interrupt sets a flag every ~100 ms.
2. The main loop reads touch coordinates via `getTouchpad()`.
3. The delta between the current and last position updates ball coordinates.
4. Coordinates are clamped to the display bounds (480x320).

## Gesture detection
- `onTouchTimer`, `offTouchTimer`, and `doubleClickControl` form a simple state machine.
- A short touch-release-touch sequence toggles the ball color.

## Rendering details
- Touchpad background: `fillRoundRect()` and `drawRoundRect()`
- Ball: `fillCircle()` with clear-and-redraw for smooth animation
- Text: `printxyStr()` for headers and labels