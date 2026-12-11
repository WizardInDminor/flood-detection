# Firmware

The application is written in C++ using the Arduino ESP32 framework. See [Architecture](architecture.md) for module responsibilities and the generated API Reference for source-level details.

## Ultrasonic measurement

The sensor module drives Trigger low for 2 µs, then high for 10 µs. `pulseIn(PIN_ECHO, HIGH, 30000)` measures the returning pulse. Distance is computed using nominal sound velocity 0.0343 cm/µs (343 m/s):

$$
d=\frac{t_{echo}\times0.0343}{2}
$$

The factor of two accounts for round-trip travel. A zero pulse duration indicates timeout. Converted distances below 25 cm or above 450 cm are rejected. These limits are inclusive at their boundaries.

## Acquisition and filtering

Each cycle attempts five pings, with a programmed 30 ms delay after each attempt, including the last. Accepted samples are sorted; the selected value is `samples[valid / 2]` (upper-middle for an even count). For example, sorting 101, 100, 102, 145 and 101 cm yields 100, 101, 101, 102, 145 cm; the median is 101 cm.

One accepted ping is sufficient to produce a valid result, so filtering offers limited protection when most pings are rejected. If no samples are accepted, the module returns −1.0. Filtering reduces short-term variation but cannot correct systematic error.

## Water-level calculation

For a valid distance, the raw level is $h=H-d$ and the reported level is $L=\max(0,h)$, where $H$ is the configured height above the zero-water reference. For example, with a 350 cm configuration and a measured distance of 330 cm, the reported level is 20 cm. An invalid distance is propagated as −1 rather than clamped to zero.

## Configuration and alert evaluation

| Parameter | Current repository value |
| --- | ---: |
| `MOUNT_HEIGHT_CM` | 350 cm (proposed installation) |
| `SENSOR_BLIND_ZONE_CM` | 25 cm |
| `SENSOR_MAX_RANGE_CM` | 450 cm |
| `SENSOR_MEDIAN_SAMPLES` | 5 |
| `SENSOR_READ_INTERVAL_MS` | 500 ms |
| `DISPLAY_UPDATE_INTERVAL_MS` | 250 ms |
| `TELEMETRY_PUBLISH_INTERVAL_MS` | 1,000 ms |
| `RAPID_RISE_CM_PER_MIN` | 5 cm/min (reserved, not implemented) |

The alert module first tests for a negative level, then checks thresholds in descending order. The display independently applies the same thresholds and handles negative values with its dedicated error screen.

| Enum | Valid level condition | V1 string | Event code |
| --- | --- | --- | --- |
| `NORMAL` | 0 ≤ L < 7.62 cm | Normal | None |
| `CAUTION` | 7.62 ≤ L < 15.24 cm | Caution | `flood_caution` |
| `WARNING` | 15.24 ≤ L < 30.48 cm | Warning | `flood_warning` |
| `DANGER` | L ≥ 30.48 cm | Danger | `flood_danger` |
| `SENSOR_FAULT` | Invalid acquisition (−1) | Sensor Fault | `sensor_fault` |

Events are evaluated at connected telemetry publication, not every measurement. There is no alert hysteresis or persistence criterion. See [Telemetry](telemetry.md).

### Threshold selection

The 3, 6 and 12 inch escalation thresholds were selected using roadway flooding exposure classifications in the [Portsmouth and Chesapeake Joint Land Use Study](https://www.hrtpo.org/DocumentCenter/View/4268/Supplemental-Information---Roadway-Flooding-PDF). [National Weather Service flood safety guidance](https://www.weather.gov/safety/flood-turn-around-dont-drown) also identifies hazards associated with shallow moving water. These are prototype escalation criteria, not certified safe-travel limits.

## Scheduling and timing

The main loop records `millis()`, services telemetry, then evaluates the sensor, display and publication intervals in that order. The same timestamp is used for the three checks in each pass. The sensor result and alert state are cached. No fixed main-loop delay is active; sensor acquisition, serial output, display operations and network servicing can affect actual execution periods.

| Acquisition parameter | Value |
| --- | ---: |
| Trigger low preparation | 2 µs |
| Trigger high | 10 µs |
| Echo timeout | 30 ms |
| Delay after each ping | 30 ms |
| Pings | 5 |

Five delays total 150 ms. Five maximum-duration Echo waits add approximately 150 ms, giving a nominal combined waiting budget of 300 ms before other overhead. This is not a guaranteed worst-case execution time. Selected static tests recorded mean acquisition durations near 270 ms and cycle-start intervals near 500 ms.

```mermaid
flowchart TD
    A[Start] --> B[Initialize serial, sensor, OLED and telemetry]
    B --> C[Read millis and service telemetry]
    C --> D{Sensor due: 500 ms?}
    D -->|Yes| G[Acquire, filter, calculate and classify]
    D -->|No| E{Display due: 250 ms?}
    G --> E
    E -->|Yes| H[Update OLED from cached level]
    E -->|No| F{Telemetry due: 1000 ms?}
    H --> F
    F -->|Yes| I[Publish level and state if connected]
    F -->|No| C
    I --> C
```

## Structured diagnostics

`LOG_SENSOR_DIAGNOSTICS` is enabled in `sensor.cpp`. Records are buffered during acquisition and printed afterward at 115200 baud, reducing interference from printing between pings. Cycle identifiers associate raw measurements with processed results.

| Record | Contents |
| --- | --- |
| `SENSOR_CONFIG` | Mounting height, range, samples, target interval, timeout, delay, nominal sound velocity |
| `PING` | Cycle, ping number, trigger timestamp, trigger gap, Echo duration, converted distance and validation result |
| `CYCLE` | ID, start time, acquisition duration, attempts, acceptance/rejection counts and median |
| `LEVEL` | Cycle, raw level, reported level and clamping flag |

### Individual ping fields

| Field | Meaning |
| --- | --- |
| `cycle`, `ping` | Acquisition identifier and index within batch |
| `trigger_us` | Software timestamp immediately before requesting the rising edge |
| `gap_us` | Time since prior trigger, or `NA` for the first |
| `echo_us` | Measured duration, zero for timeout |
| `cm` | Converted distance, `NA` for timeout |
| `result` | `ACCEPTED`, `TIMEOUT`, `BELOW_MIN`, or `ABOVE_MAX` |

The acquisition duration includes all five programmed delays but excludes sorting and diagnostic printing. The timestamp is not a direct electrical edge measurement. The `LEVEL` record uses `NA` for raw/clamped fields when acquisition fails and reports −1.00. The main sketch also prints the level and state. Telemetry prints publication and state-transition messages; these are not acknowledgments of cloud receipt.

The [Testing](testing.md) page documents the Python analysis workflow and independent electrical verification.

## Known limitations

The initial cached level and state are zero and Normal before the first valid acquisition. A near-sensor surface can cause a fault instead of a Danger classification. Fixed sound speed causes temperature-dependent error; no temperature compensation, hysteresis, repeated-failure tracking, offline event queue, rate-of-rise logic or active local LED/buzzer outputs are implemented.
