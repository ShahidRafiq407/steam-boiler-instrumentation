# Steam Boiler Instrumentation Prototype

Embedded controller prototype that tracks temperature, pressure and water level and shows the controller state on a local display.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete Steam Boiler Instrumentation Prototype guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/steam-boiler-instrumentation-prototype/).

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

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32-C3 Super Mini | Acquires and presents instrument readings | Original hardware designation |
| MAX6675 thermocouple interface | Reads temperature | Three controller-side interface signals |
| ADS1115 ADC | Reads the pressure channel in the original design | External I2C ADC |
| Water-level probe | Provides an instrumentation input | GPIO2 in the original firmware |
| SH1106 OLED | Displays measurements and state | 128 by 64 pixels, I2C |
| Buzzer and push button | Provide local notifications and input | Documented in the original source |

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

## Release notes

- The source is a read-only extraction of the original V2.0 sensor interfaces. It displays raw pressure-channel ADC readings from a low-voltage bench fixture. The original network and load-control modules are outside the public bench implementation.

## Source files

- [source/firmware/bench/platformio.ini](source/firmware/bench/platformio.ini)
- [source/firmware/bench/src/main.cpp](source/firmware/bench/src/main.cpp)

## Project images

![Original controller board and local OLED display.](assets/images/controller-and-oled.webp)
*Original controller board and local OLED display.*

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
