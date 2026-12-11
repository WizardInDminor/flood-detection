# Project Management

## Scope and team

The IoT-Based Flood Detection and Early Warning System was developed for Old Dominion University's ENGT 434/435W Electrical Engineering Technology senior design program. The Phase II development and evaluation period was 16 weeks. The objective was a functional proof of concept, not a certified roadway monitoring network.

| Team member |
| --- |
| Matthew Sicard |
| Faith Bah |
| Reinier Santana |
| Sebastian Barrera |

Faculty advisor: Thong C. Le. Hardware integration, firmware, cloud monitoring, experimental verification and documentation were collaborative activities.

## Development approach and milestones

The team evaluated components individually, integrated modular firmware, then refined the design based on electrical measurements and integrated experiments. The schedule covered software development, system integration, testing and closeout.

![Phase II Gantt chart](images/project_gantt.png)

*Planned project schedule from the technical report, not a record of actual completion dates.*

| Development area | Outcome |
| --- | --- |
| Hardware evaluation | ESP32, ultrasonic modules and OLED integrated |
| Firmware organization | Sensor, alert, display, telemetry and configuration modules |
| Measurement processing | Distance conversion, median filtering, clamping and fault indication |
| Electrical characterization | Logic analyzer, multimeter and oscilloscope measurements |
| Diagnostics | Buffered per-ping records and acquisition summaries |
| Warning classification | 3, 6, 12 inch thresholds established |
| Cloud integration | V0/V1 telemetry and four notification events |
| Communication resilience | Blocking initialization revised and recovery evaluated |
| Experimental validation | Static, dynamic and fault/recovery datasets |
| Modeling | Temperature-dependent indication error evaluated |
| Distributed monitoring | Two independently authenticated nodes demonstrated |
| Documentation | MkDocs, Doxygen, source repository, data and academic materials |

## Requirements traceability

The original project description called for design diagrams, preliminary hardware and Blynk testing in ENGT 434, followed by integrated monitoring, warning, validation and demonstration in ENGT 435W. The table maps those objectives to available evidence.

| Requirement | Implementation / evidence |
| --- | --- |
| ESP32 and waterproof ultrasonic sensing | [Hardware](hardware.md): integrated JSN-SR04T/AJ-SR04M configurations |
| System design and block diagram | [Architecture](architecture.md) and reference schematic |
| Water-level calculation and classification | [Firmware](firmware.md): conversion, filtering, thresholds |
| Local OLED monitoring | Display module and [electrical verification](testing.md#electrical-signal-verification) |
| Remote monitoring and warning | [Telemetry](telemetry.md): Blynk datastreams and four demonstrated event types |
| System testing and validation | [Testing](testing.md): representative electrical, static, dynamic and integration results |
| Integrated prototype demonstration | Two-node monitoring and functional experiments documented; formal submission materials listed under [Final Deliverables](deliverables.md) |

These results establish the principal proof-of-concept functions under selected test conditions. Deployment-grade accuracy, environmental durability and warning reliability remain outside the demonstrated scope.

## Scope decisions

| Enhancement | Status |
| --- | --- |
| Local audible alarm | Not implemented; GPIO reserved |
| Local status LEDs | Not implemented; GPIOs reserved |
| Rate-of-rise detection | Not implemented; threshold reserved |
| Cloud historical trends | Demonstrated through Blynk |
| Offline telemetry/event storage | Not implemented |
| Multiple monitoring locations | Two-node demonstration completed |

## Closeout resources

The source repository retains firmware, test sketches, raw records, scripts and charts. MkDocs provides system documentation; Doxygen provides source-level API reference. The academic report contains detailed methods, calculations, figures and appendices. The presentation and poster summarize the project for review.

See [Engineering Design Considerations](design-considerations.md) for risk analysis, trade-offs and remaining work. See [Final Deliverables](deliverables.md) for the status of the submission materials.
