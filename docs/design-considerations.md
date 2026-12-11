# Engineering Design Considerations

The prototype balances functional capability, implementation complexity, measurement performance, and public safety. Experimental observations and analytical modeling informed design refinements and identified residual risks.

## Engineering standards and specifications

| Design reference | Application |
| --- | --- |
| [IEEE 802.11-2024](https://standards.ieee.org/ieee/802.11/10548/) | Wireless LAN communication |
| [IETF RFC 9293](https://www.rfc-editor.org/rfc/rfc9293.html) | TCP-based networking |
| [IEC 61010-1:2010+A1:2016](https://webstore.iec.ch/en/publication/59769) | Consideration of equipment and electrical safety |
| [IEC 60529](https://webstore.iec.ch/en/publication/2452) | Enclosure protection and water exposure |
| [IEC 60812:2018](https://webstore.iec.ch/en/publication/26359) | FMEA methodology |
| [NXP UM10204](https://www.nxp.com/docs/en/user-guide/UM10204.pdf) | I2C interface specification |
| [ESP32-WROOM-32 datasheet](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.html) | GPIO electrical compatibility |

These are references from the technical report, not claims of formal compliance, certification, or regulatory approval. The assembled prototype was not assessed for certification.

## Design trade-offs

| Decision | Benefit | Limitation |
| --- | --- | --- |
| Fixed 343 m/s sound velocity | No additional temperature sensor or compensation logic | Temperature-dependent systematic error |
| Five-ping median filtering | 18.5–42.0% lower observed sample SD | Acquisition time; cannot eliminate systematic offset |
| Proposed 350 cm sensor height | Reduced accessibility and potential tampering | Greater absolute temperature error and mounting requirements |
| Configurable reference height | Accommodates test and installation geometry | Depends on calibration and correct configuration |
| Characterized direct 3.3 V Echo interface | Avoids attenuation of original divider | Limited observed voltage margins; variant-specific characterization required |
| Elapsed-time scheduling | Separates target intervals | Synchronous operations prevent guaranteed deadlines |
| Electrical testing of hardware | Measures actual signal behavior | Does not characterize untested operating conditions |
| Local processing | Acquisition and classification can continue without cloud connection | Does not guarantee remote warnings |
| Wi-Fi and cloud monitoring | Remote visualization, history and notifications | Network and cloud dependency |
| State-transition events | Avoid repeated events for an unchanged published state | Transient states can be missed; repeated crossings can generate events |
| Independent device authentication | Consolidated monitoring | Firmware/configuration consistency must be managed |

### Measurement and installation

Static measurements were repeatable (filtered SD 0.0349–0.0539 cm) but showed about 4 cm positive distance bias. Filtering and calibration therefore address different problems. At the proposed height, the temperature model predicts that a true 7.62 cm depth could report 0 cm at 0 °C or 19.70 cm at 40 °C. This is a modeled classification discrepancy, not a measured field result.

### Electrical interface

The reference 5 V design uses a divider; the characterized AJ-SR04M operated directly at 3.3 V. The observed Echo voltage extrema were within the referenced limits but left narrow margins. Probe-grounding and bandwidth-dependent Trigger transients prevented definitive electrical transient assessment. See [Hardware](hardware.md) and [Testing](testing.md).

### Communication resilience

The team identified blocking network initialization during early testing and revised it to avoid waiting for association. Local acquisition continued during the selected offline and interruption experiments; telemetry resumed without restart. Two temporary Caution states were not published during the interruption. Local resilience and remote warning reliability are separate requirements.

## Failure Modes and Effects Analysis

The preliminary FMEA assessed ultrasonic sensing, controller operation, communications, power/electrical interfaces, display and environmental exposure. The risk priority number is $RPN=S\times O\times D$, with severity, occurrence and detection-difficulty ratings. Scores are preliminary engineering judgments, not measured probabilities.

![Preliminary FMEA](images/fmea.png)

*Original preliminary risk assessment, retained from report Appendix A3.*

| Failure mode | Preliminary RPN |
| --- | ---: |
| Water/moisture exposure | 280 |
| Ultrasonic sensor | 270 |
| Power/electrical interface | 150 |
| ESP32 controller | 108 |
| Wi-Fi/Blynk | 105 |
| OLED | 30 |

### Implemented mitigation and residual risk

| Concern | Implemented mitigation | Residual limitation |
| --- | --- | --- |
| Anomalous samples | Median filtering | Systematic error and low valid sample counts |
| Invalid distance | Timeout and range checks | Some incorrect readings remain in accepted range |
| No accepted samples | Explicit fault state, OLED error, remote fault event | Near-sensor water can be classified as fault; remote event depends on connectivity |
| Unavailable network | Non-waiting association and auto-reconnect | Missed events and stale data; recovery not guaranteed for every outage |
| Credential exposure | Separate untracked `secrets.h` | Public artifacts still require review |
| Environmental exposure | Waterproof sensing element and separation of electronics from water in tests | Enclosure and long-term exposure unvalidated |

Below-range fault recovery and communication recovery were demonstrated under selected conditions. The original RPN scores are retained because the experimental program did not establish statistically justified failure frequencies.

## Professional ethics and public safety

The [NSPE Code of Ethics](https://www.nspe.org/career-growth/nspe-code-ethics-engineers) prioritizes public safety, health and welfare. Incorrect or unavailable information can create hazards or reduce trust. This prototype evaluates water depth, not velocity, roadway integrity, submerged hazards or vehicle-specific operating limitations. A Normal classification does not establish that a roadway is safe to traverse. Stale dashboard information is not evidence of current conditions.

The prototype is a proof of concept, not a certified public life-safety notification system. Further calibration, environmental, electrical and communication validation is necessary before operational deployment.

## Future development

The following suggested priorities follow from the documented limitations; they are not additional completed deliverables or a committed team schedule.

| Priority | Proposed improvement | Objective |
| --- | --- | --- |
| High | Temperature compensation and multi-point calibration | Reduce systematic measurement error |
| High | Field-height and full-range testing | Establish performance at proposed geometry |
| High | Environmental enclosure and electrical characterization | Reduce hardware exposure and signal-integrity risk |
| High | Measurement freshness, event buffering and recovery tests | Improve interpretation and remote warning reliability |
| Medium | Hysteresis or persistence criteria | Reduce classification churn near thresholds |
| Medium | Distributed firmware/configuration management | Ensure consistent node behavior and installation calibration |
| Future | Rate-of-rise monitoring | Detect rapid changes |
| Future | LED and audible warnings | Improve local accessibility |

Additional work should evaluate notification latency, extended network reliability, comparative sensor performance, mechanical mounting and tamper resistance. See the [experimental results](testing.md) for the evidence motivating these priorities.
