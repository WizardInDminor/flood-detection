# Flood Detection System

An IoT-based flood detection and early warning prototype developed for Old Dominion University's Electrical Engineering Technology senior design program (ENGT 434/435W).

Roadway flooding presents risks to public safety and infrastructure, particularly in low-lying regions such as Norfolk and Hampton Roads. This project investigates the feasibility of compact, distributed water-level monitoring using an ESP32, non-contact ultrasonic sensing, an OLED display, and Blynk.

## Implemented capabilities

The ESP32 measures ultrasonic Echo pulse duration, rejects invalid measurements, selects the median of up to five accepted samples, and calculates water level relative to a configurable reference. It classifies the result as Normal, Caution, Warning, Danger, or Sensor Fault. The OLED provides local indication; Blynk provides remote telemetry and state-transition notifications. Independently authenticated monitoring nodes can share a consolidated dashboard.

## Demonstrated results

| Metric | Selected experimental result |
| --- | ---: |
| Completed static acquisition cycles | 1,010 |
| Accepted ultrasonic attempts | 5,050 |
| Intended static classifications | 1,010 of 1,010 |
| Absolute distance error at one physical reference | approximately 2% |
| Reduction in sample standard deviation | 18.5–42.0% |
| Target acquisition interval | 500 ms |

Dynamic filling, sensor fault recovery, offline acquisition, telemetry recovery, four smartphone notification types, and simultaneous monitoring of two geographically separated devices were also demonstrated. These results characterize selected experiments, not certified field performance. See [Testing](testing.md) and [Engineering Design Considerations](design-considerations.md).

## Explore the project

| Page | Content |
| --- | --- |
| [Architecture](architecture.md) | Modules, scheduling and distributed monitoring |
| [Hardware](hardware.md) | Reference and characterized wiring, installation |
| [Firmware](firmware.md) | Algorithms, thresholds, timing and diagnostics |
| [Communications](communications.md) | Trigger/Echo, I2C, serial and network interfaces |
| [Telemetry](telemetry.md) | Blynk setup, events and dashboards |
| [Testing](testing.md) | Methods, measured results and analytical model |
| [Engineering Design Considerations](design-considerations.md) | Standards, FMEA, risks and future work |
| [Project Management](project-management.md) | Scope, milestones and requirements |
| [Final Deliverables](deliverables.md) | Academic submission materials |

The API Reference navigation entry opens the generated Doxygen source reference on the combined deployed site.

## Getting started

### Hardware

| Component | Description |
| --- | --- |
| Controller | ESP32 ESP-WROOM-32 development board |
| Sensor | JSN-SR04T or AJ-SR04M |
| Display | SH1106 128 × 64 I2C OLED |
| Signal conditioning | Echo voltage divider where required |
| Other | Appropriate regulated supply, common ground, breadboard, jumpers, USB data cable |

TRIG = GPIO 5, ECHO = GPIO 18, SDA = GPIO 21, SCL = GPIO 22. The reference sensor interface uses a 5 V supply and a divider; the characterized AJ-SR04M configuration uses 3.3 V and direct Echo connection. Never connect a 5 V Echo directly to an ESP32 input. Follow [Hardware](hardware.md) for configuration-specific connections.

### Development environment

The following versions were recorded in the working development environment in October 2026; other versions were not verified by the team.

| Dependency | Version | Installation |
| --- | --- | --- |
| ESP32 by Espressif Systems | 3.3.11 | Arduino Boards Manager |
| U8g2 by oliver | 2.36.19 | Arduino Library Manager |
| Blynk by Blynk | 1.3.5 | Arduino Library Manager |
| Arduino CLI (optional) | 1.5.1 | Development tool |

`Arduino.h` and `WiFi.h` are included with the ESP32 core; `<algorithm>`, `<cstdio>` and `<cstdint>` are provided by the C++ toolchain. Arduino IDE version was not recorded. Python, MkDocs and Doxygen are documentation/analysis tools, not firmware runtime dependencies.

### Obtain the repository

In [GitHub Desktop](https://desktop.github.com/), use File > Clone Repository > URL and enter `https://github.com/WizardInDminor/flood-detection.git`. Use Fetch Origin and Pull Origin to retrieve later changes. Alternatively:

```bash
git clone https://github.com/WizardInDminor/flood-detection.git
```

### Configure Arduino IDE

1. Under File > Preferences, add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs.
2. Open Boards Manager and install the documented ESP32 package version.
3. Open Library Manager and install the documented U8g2 and Blynk versions.
4. Verify the installed versions in the respective managers.

### Configure Wi-Fi and Blynk

In the inner `flood-detection/` firmware directory, copy `secrets.h.example` to `secrets.h`. Create a Blynk template and device and enter the appropriate credentials:

```cpp
#define BLYNK_TEMPLATE_ID   "TMPLxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "Flood Monitor"
#define BLYNK_AUTH_TOKEN    "your-device-auth-token"
#define WIFI_SSID           "your-network"
#define WIFI_PASSWORD       "your-password"
```

Do not commit `secrets.h` or actual credentials. Configure V0 as a numeric water level in centimeters and V1 as a string. Configure the four event codes described in [Telemetry](telemetry.md), and enable notification delivery as needed. Each monitoring node requires its own device token.

### Configure and upload

Open `flood-detection/flood-detection.ino` in Arduino IDE. Keep all accompanying `.cpp` and `.h` files in that folder. Select the appropriate ESP32 board (ESP32 Dev Module for the documented prototype) and serial port. Verify, upload, and open the Serial Monitor at 115200 baud.

Review `config.h` before testing. The repository's 350 cm mounting-height parameter represents a proposed field installation, not the physical height used in all experiments. Set the parameter to suit the test arrangement and verify the electrical interface before powering the sensor.

## Documentation tools

MkDocs provides the human-oriented documentation; Doxygen generates the implementation reference from firmware comments. The existing GitHub Actions workflow builds MkDocs, generates Doxygen and copies `build/doxygen/html` into `site/api` before deployment.

Install [Doxygen](https://www.doxygen.nl/download.html) and ensure it is on PATH. From the repository root:

```bash
python -m pip install mkdocs-material
mkdocs build
doxygen Doxyfile
```

To preview MkDocs alone, run `mkdocs serve`. The API reference is generated separately; for a combined preview, copy `build/doxygen/html` to `site/api` after building and serve `site/` with `python -m http.server 8000 --directory site`. On Windows PowerShell use `Copy-Item build/doxygen/html site/api -Recurse` when `site/api` does not exist; on macOS/Linux use `cp -r build/doxygen/html site/api`. Open `http://localhost:8000/`. A MkDocs-only preview will not contain the generated API unless it is separately integrated.

Do not commit generated `site/` or Doxygen output. The existing Doxygen configuration excludes `secrets.h` from source documentation.

## Prototype status

The project is an experimental proof of concept. Calibration, temperature compensation, environmental protection, and remote warning reliability require further validation before field deployment. A Normal classification does not establish that a roadway is safe to traverse. Local LEDs, audible warnings and rate-of-rise monitoring remain unimplemented enhancements.

[Source repository](https://github.com/WizardInDminor/flood-detection) · [Hosted documentation](https://wizardindminor.github.io/flood-detection/)
