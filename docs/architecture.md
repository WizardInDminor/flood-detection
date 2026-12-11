# System Architecture

The firmware separates measurement, classification, display and networking into modules. The main Arduino sketch coordinates these responsibilities using shared configuration constants.

## Software modules

| Module | Responsibility |
| --- | --- |
| `config.h` | GPIO assignments, geometry, accepted range, thresholds and scheduling |
| `sensor.h/.cpp` | Trigger/Echo acquisition, range validation, median filtering, level conversion, diagnostics |
| `alerts.h/.cpp` | Pure threshold classification and human-readable state names |
| `display.h/.cpp` | SH1106 initialization, level display and fault screen |
| `telemetry.h/.cpp` | Wi-Fi/Blynk servicing, publication and state-transition events |
| `flood-detection.ino` | Initialization, cached level/state and elapsed-time scheduling |
| `secrets.h` | Local, untracked network credentials and Blynk token |

The display independently evaluates the same configured thresholds using the latest level; it does not receive the alert enum. Telemetry receives both the level and the alert state from the main sketch. See [Firmware](firmware.md) and the generated API Reference for details.

## Data flow

```mermaid
flowchart TD
    A[Ultrasonic sensor] --> B[Acquire five pings]
    B --> C[Reject timeout and out-of-range samples]
    C --> D{Any accepted samples?}
    D -->|Yes| E[Median and level conversion]
    D -->|No| F[Invalid level: -1]
    E --> G[Main sketch caches level]
    F --> G
    G --> H[Alert evaluation]
    G --> I[OLED evaluates level or displays error]
    G --> J[Telemetry publication]
    H --> J
    J --> K[Blynk cloud]
```

## Program execution

`setup()` initializes serial communication at 115200 baud, the sensor, OLED, and telemetry. Telemetry configures Blynk, enables Wi-Fi station mode and automatic reconnection, then initiates association without waiting for successful connection.

`loop()` takes a `millis()` timestamp, services telemetry, then checks three independent elapsed-time conditions.

| Activity | Target interval | Target frequency |
| --- | ---: | ---: |
| Sensor acquisition and classification | 500 ms | 2 Hz |
| OLED refresh | 250 ms | 4 Hz |
| Telemetry publication | 1,000 ms | 1 Hz |

The latest level and state are retained between acquisitions. Display updates may repeat the latest reading; they do not trigger new acquisitions. The main loop has no active fixed delay, but acquisition is synchronous and network service may also introduce latency. These intervals are targets, not real-time deadlines.

## Operational independence

Local measurement and classification do not require an established cloud connection. Blynk servicing occurs when Wi-Fi is connected; publication is skipped if Blynk is disconnected. Automatic Wi-Fi reconnection supports recovery. No offline measurements or events are queued. Testing demonstrated continued acquisition during offline operation and resumption of telemetry without a restart; it did not establish immunity to every possible network delay.

## Distributed monitoring

```mermaid
flowchart TD
    A[Node A: Maine] -->|Independent Wi-Fi and token| C[Blynk cloud]
    B[Node B: Virginia] -->|Independent Wi-Fi and token| C
    C --> D[Consolidated dashboard]
    C --> E[Smartphone notifications]
```

Each node calculates water level locally and has its own sensor, ESP32, OLED, token and configuration. A common Blynk template supports consolidated monitoring. Two geographically separated nodes were demonstrated, although the Virginia node used legacy thresholds at the time of capture. Deployment would require consistent firmware and installation-specific calibration. See [Telemetry](telemetry.md).

## Design limitations

A failed acquisition propagates a negative level to the display and alert logic. The initial cached state is Normal with a zero level before the first measurement; this is not a validated reading. LED/buzzer outputs and rapid-rise logic are reserved or planned, not implemented. See [Engineering Design Considerations](design-considerations.md).
