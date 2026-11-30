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
