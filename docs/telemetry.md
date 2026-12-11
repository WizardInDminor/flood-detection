# Telemetry

Blynk provides cloud-based remote monitoring, historical trends, device status and warning notifications. The firmware uses `WiFi.h` and `BlynkSimpleEsp32.h` with the ESP32 Arduino core. The Blynk library's MIT license notice retained from the original documentation is included below.

## Configuration

Create a Blynk template and one device per monitoring node. Copy `flood-detection/secrets.h.example` to `secrets.h` in the same directory and set the template ID, template name, unique device authentication token, Wi-Fi SSID and password. The file must be included before Blynk headers and must not be committed. See [Getting Started](README.md#getting-started).

| Virtual pin | Data type | Meaning |
| --- | --- | --- |
| V0 | Numeric | Water level in centimeters; −1 indicates fault |
| V1 | String | Normal, Caution, Warning, Danger, Sensor Fault |

Configure the numeric datastream to preserve decimal values and accommodate the −1 fault sentinel if it is to be displayed. A dashboard may format values in other units, but the firmware publishes centimeters. A fault sentinel is not a physical depth.

## Connection and publication

`telemetry::begin()` configures Blynk, sets station mode, enables automatic Wi-Fi reconnection and initiates association. `telemetry::run()` services Blynk when Wi-Fi is connected. The main loop calls `telemetry::publish()` on its 1,000 ms target schedule, not via `BlynkTimer`. Publication is skipped when `Blynk.connected()` is false.

The implementation calls `Blynk.virtualWrite()` for V0 and V1, then compares the current state with the last state recorded during connected publication. The initial comparison state is Normal.

## Notification events

| Firmware event code | Display name |
| --- | --- |
| `flood_caution` | Flood Caution |
| `flood_warning` | Flood Warning |
| `flood_danger` | Flood Danger |
| `sensor_fault` | Sensor Fault |

Configure these exact event codes in the template and enable the desired smartphone notifications in Blynk. A changed non-Normal state calls `Blynk.logEvent()`; a changed Normal state updates the stored state without an event. Downward transitions into non-Normal states also generate events. An unchanged state does not repeatedly generate events. The stored state records firmware publication activity, not confirmed cloud receipt.

```mermaid
flowchart TD
    A[Publish called] --> B{Blynk connected?}
    B -->|No| R[Return]
    B -->|Yes| C[Write V0 and V1]
    C --> D{State changed?}
    D -->|No| P[Print publication message]
    D -->|Yes| E{Normal?}
    E -->|No| F[Log corresponding event]
    E -->|Yes| G[Update last state]
    F --> G
    G --> P
    P --> R
```

## Dashboard and notification verification

The report documents mobile water-level and state indication, historical trends, notification history and lock-screen delivery for all four event types. Figures A5.6–A5.8 in the technical report provide supporting evidence. See [Testing](testing.md#integrated-system-verification).

## Distributed monitoring

Two independently authenticated ESP32 devices reported simultaneously from Maine and Virginia through a common template and consolidated dashboard. Individual measurements, state, connection status, historical trends and device-specific events were visible.

At the time of the report's Figure A5.9 capture, the Virginia node ran legacy thresholds: its reported 98.85 cm was classified Caution. That observation demonstrates multi-node communication rather than identical classification across matching configurations. Future deployment requires consistent firmware versions and independently validated installation parameters.

## Limitations

State comparison occurs only during connected publication. A transient condition between publications or entirely during an interruption can be missed. No offline measurements or events are buffered. Reconnection resumes current-state monitoring, not historical delivery. Blynk event generation does not itself guarantee delivery to a phone; the platform and device notification settings also matter. Stale dashboard readings must not be interpreted as current safe conditions.

## Third-party library notice

The following Blynk MIT license notice is retained from the original project telemetry documentation.

```text
The MIT License (MIT)

Copyright (c) 2015 Volodymyr Shymanskyy

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
