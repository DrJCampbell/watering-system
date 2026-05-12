# Plant Watering System (Arduino Nano)

An automated physical watering system that uses a sealed bottle reservoir, gravity-fed tubing, and an Arduino-controlled solenoid valve to water plants at regular intervals.

## 1. Project Goals

This prototype is designed to:

- Deliver a repeatable amount of water once per day.
- Use simple, low-cost parts and easy wiring.
- Be configurable for different plants by changing valve-open duration.
- Run for long periods between refills (depending on reservoir size).
- Provide a clean upgrade path to moisture-sensor feedback control.

## 2. System Overview

### Hydraulic design

- A water bottle acts as the reservoir.
- The bottle lid is sealed and has two tubes:
	- **Air tube**: allows air into the bottle so water can flow.
	- **Water tube**: carries water out under gravity.
- A 3 mm tube-compatible normally closed solenoid valve is installed in the water line.
- When the valve opens, water flows to the plant.

### Electronics design

- **Controller**: Arduino Nano.
- **Actuation**: Solenoid valve driven through a transistor/MOSFET stage (never directly from an Arduino pin).
- **Protection**: Flyback diode across valve coil.
- **Keepalive load**: LED on digital pin D7 pulses to prevent USB battery auto-shutdown at low idle current.
- **Valve activity indicator**: LED on digital pin D6 mirrors valve state for quick visual diagnostics.
- **Optional sensor**: Soil moisture sensor on an analog input for future adaptive watering.

## 3. Repository Layout

- `arduino/watering_system/watering_system.ino`: Firmware for fixed interval mode and optional moisture mode.
- `docs/hardware.md`: Bill of materials, wiring details, enclosure, and plumbing notes.
- `docs/calibration.md`: Procedure to tune watering duration and schedule.
- `docs/operations.md`: Setup, daily use, and maintenance checklist.

## 4. Quick Start

1. Build the hydraulic assembly and electronics following `docs/hardware.md`.
2. Open `arduino/watering_system/watering_system.ino` in the Arduino IDE.
3. Select **Board: Arduino Nano** and the correct USB port.
4. If upload fails on a classic Nano clone, set **Processor: ATmega328P (Old Bootloader)**.
5. Upload firmware.
6. Open Serial Monitor at 9600 baud to confirm timing and cycle events.
7. Calibrate valve open duration using `docs/calibration.md`.

## 5. Prototype Firmware Behavior

Default behavior is fixed-time watering:

- Every 24 hours, open valve for 20 minutes.
- Print status and cycle count to Serial.
- Keep valve closed at all other times.
- Pulse keepalive LED continuously (10 s on / 10 s off).
- Turn status LED on whenever valve is commanded open.

Alternative optional behavior (compile-time flag):

- Read soil moisture from analog pin.
- Water only if moisture is below threshold.

## 6. Electrical Safety and Reliability Notes

- Do not power a valve coil from Arduino 5V pin unless current draw is safely within limits.
- Prefer a dedicated 5V supply for valve + common ground with Arduino.
- Keep electronics isolated from water paths.
- Use strain relief on tubing and wiring to avoid leaks and disconnects.

## 7. Future Enhancements

- Adaptive moisture-based control with hysteresis and debounce.
- Real-time clock (RTC) for wall-clock schedule and better long-term timing.
- Battery operation with low-power sleep modes.
- Multi-zone watering with additional valves.
- Permanent enclosure and perfboard/PCB finalization.
