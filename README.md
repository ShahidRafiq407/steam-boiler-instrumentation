# Steam Boiler Instrumentation Prototype

Embedded controller prototype that tracks temperature, pressure and water level and shows the controller state on a local display.

![Assembled controller board and display for the instrumentation demonstrator](assets/project.webp)

**Stage** · Controller prototype

## System overview

```mermaid
flowchart TD
    n0["Temperature, pressure and water level"] --> n1["Sensor acquisition"]
    n1["Sensor acquisition"] --> n2["Controller state"]
    n2["Controller state"] --> n3["Display, alerts and telemetry"]
```

## Project notes

- The firmware separates measurement, state handling, telemetry and alerts.
- The photo shows the controller board and its local status display.

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32-C3 Super Mini | Water-level input | GPIO2 | Controller measurement input. |
| ESP32-C3 Super Mini | MAX6675 SO | GPIO5 | Thermocouple interface data from the module. |
| ESP32-C3 Super Mini | MAX6675 chip select | GPIO6 | Thermocouple interface logic. |
| ESP32-C3 Super Mini | MAX6675 clock | GPIO7 | Thermocouple interface logic. |
| ESP32-C3 Super Mini | I2C SDA | GPIO8 | Explicit controller bus pin. |
| ESP32-C3 Super Mini | I2C SCL | GPIO9 | Explicit controller bus pin. |
| ESP32-C3 Super Mini | Pressure measurement | ADS1115 A0 | External ADC channel read by the pressure routine. |
| ESP32-C3 Super Mini | Buzzer status output | GPIO20 | Local alerts. |
| ESP32-C3 Super Mini | User button | GPIO21 | Local interface input. |

## Setup and verification

1. Use the guide to review the sensor inputs, the display and the telemetry state.
2. Work on an isolated logic fixture with no heater, pump, pressure source or energized load attached.
3. Use recorded or simulated sensor data to review what the display and alerts report.

## Configuration notes

- Pin source: Steam Boiler Controller v2.0 src/main.cpp, SHA-256 prefix fa7ade920c13. This table covers the instrumentation interface.
