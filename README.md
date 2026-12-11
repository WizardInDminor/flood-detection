# IoT-Based Flood Detection and Early Warning System

ESP32 flood monitoring proof of concept developed for Old Dominion University's Electrical Engineering Technology senior design program.

**[Complete project documentation](https://wizardindminor.github.io/flood-detection/)** — architecture, hardware, firmware, telemetry, experimental results, design considerations, project management, final deliverables and generated Doxygen API reference.

## Implemented features

Non-contact ultrasonic sensing, five-ping median filtering, range validation, configurable water-level thresholds, sensor fault indication, local OLED monitoring, Blynk telemetry and smartphone notifications, Wi-Fi reconnection, structured diagnostics and independently authenticated monitoring nodes.

## Repository organization

| Path | Purpose |
| --- | --- |
| `flood-detection/` | Arduino firmware |
| `docs/` | MkDocs source and publication assets |
| `data/` | Experimental serial records and Python analysis |
| `images/` | Original generated charts |
| `diagrams/` | Control-flow diagrams |
| `test_sketches/` | Hardware test sketches |
| `Doxyfile`, `mkdocs.yml` | Documentation configuration |
| `.github/workflows/docs.yml` | Combined documentation deployment |

## Getting started

Clone with GitHub Desktop or `git clone https://github.com/WizardInDminor/flood-detection.git`. Open `flood-detection/flood-detection.ino` in Arduino IDE. The documented development baseline is ESP32 3.3.11, U8g2 2.36.19 and Blynk 1.3.5. Copy `secrets.h.example` to `secrets.h` within the firmware directory, configure credentials and do not commit them. Review hardware voltage compatibility and configuration before uploading. Use serial at 115200 baud.

See the [Getting Started guide](https://wizardindminor.github.io/flood-detection/#getting-started) for detailed setup and documentation build instructions.

## Verification

Four representative static datasets contained 1,010 completed cycles and 5,050 firmware-accepted attempts, with approximately 2% distance error at one physical reference and 18.5–42.0% reduction in sample SD after filtering. Dynamic, sensor fault, communication recovery, smartphone notification and two-device integration experiments were also demonstrated. See the site for methods and limitations.

This prototype is not a certified public life-safety system. Additional calibration, temperature compensation, environmental protection and communication reliability validation are required before field deployment.
