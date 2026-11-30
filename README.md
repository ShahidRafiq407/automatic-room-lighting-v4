# Automatic Room Lighting v4.1

An Arduino room-light controller that uses an ultrasonic doorway sensor and a light sensor. This revision confirms consecutive readings before toggling the relay.

**Stage** · Firmware prototype

## System overview

```mermaid
flowchart TD
    n0["Doorway distance and ambient light"] --> n1["Consecutive-reading filter"]
    n1["Consecutive-reading filter"] --> n2["Toggle and daylight logic"]
    n2["Toggle and daylight logic"] --> n3["Light relay"]
```

## Project notes

- The light sensor provides a daylight override.
- The toggle logic applies a cooldown and filters short ultrasonic triggers without a PIR sensor.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| Arduino Uno | Controller | Arduino Uno named in firmware comments |
| HC-SR04 | Doorway distance sensor | Ultrasonic trigger and echo |
| LDR module | Daylight override | Digital output is read by the sketch |
| Relay module | Light output control | Active-LOW firmware assignment |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino Uno (source comment) | HC-SR04 trigger | Digital 9 | Output |
| Arduino Uno (source comment) | HC-SR04 echo | Digital 8 | Input |
| Arduino Uno (source comment) | Light-sensor digital output | Digital 2 | Dark state is HIGH in firmware |
| Arduino Uno (source comment) | Light relay control | Digital 7 | Active-LOW output |

## Setup and verification

1. Use a low-voltage test load or an indicator for the relay output.
2. In a dark test condition, present a target to the doorway sensor long enough for the confirmation filter. Remove it and repeat after the cooldown to observe the second toggle.
3. Repeat with the light sensor in its daytime state and verify that the output is forced off.

## Configuration notes

- This v4.1 firmware uses consecutive ultrasonic readings and a cooldown. It does not use a PIR sensor.
- The source is an Arduino sketch-style snapshot in a .cpp file. A standalone build was not verified.

## Source files

- [source/firmware/code.cpp](source/firmware/code.cpp)

## Release notes

- The public file retains the original v4.1 sensing and relay state machine. The numbered I/O table documents firmware assignments, not mains wiring.
