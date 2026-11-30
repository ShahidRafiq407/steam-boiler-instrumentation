# Steam Boiler Instrumentation Prototype

Embedded controller prototype that tracks temperature, pressure and water level and shows the controller state on a local display.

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
