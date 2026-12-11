# Testing and Verification

Testing was iterative throughout development. The following selected experiments characterize electrical interfaces, measurement accuracy and repeatability, actual water-level tracking, classification, recovery and remote monitoring. They are not exhaustive field validation. Results are drawn from the December 2026 working technical report (Sections 3–5 and Appendices A5–A6).

## Experimental configurations

The detailed static, dynamic and electrical characterization used an AJ-SR04M operated from the regulated 3.3 V board supply with Echo connected directly to GPIO 18. Earlier logic analyzer captures used preliminary firmware settings. The repository includes `test_sketches/DisplayTest` for independent OLED verification.

| Configuration | Firmware mounting-height parameter |
| --- | ---: |
| Preliminary logic analyzer verification | 200 cm |
| Static configurations | 208–244 cm |
| Outdoor dynamic measurements | 67.5 cm |
| Fault and communication recovery | 67.5 cm (inferred from records) |
| Proposed field installation | 350 cm |

Configured height is not necessarily the independently measured physical height. Experimental records include individual ping and cycle diagnostics, reported levels and publication activity. Electrical measurements used a Saleae logic analyzer with Logic 2, Rigol DS1054Z oscilloscope and digital multimeter. Python was used for analysis and modeling.

## Electrical Signal Verification

### Logic analyzer correlation

A preliminary capture contained five Trigger/Echo sequences followed by OLED I2C communication at `0x3C`. The median Echo duration was 7,519.403 µs. Using the nominal velocity:

$$
d=\frac{7519.403(0.0343)}{2}\approx128.96\text{ cm}
$$

With the preliminary 200 cm mounting-height configuration, $L=200-d\approx71.04$ cm.

![Logic 2 capture](images/logic_analyzer_capture.png)

*Five-ping sequence and subsequent OLED communication.*

![Corresponding serial output](images/logic_analyzer_serial.png)

*Preliminary firmware record: 128.95 cm distance and 71.05 cm level.*

| Quantity | Calculated | Firmware reported | Difference at displayed precision |
| --- | ---: | ---: | ---: |
| Distance | 128.96 cm | 128.95 cm | 0.01 cm |
| Water level | 71.04 cm | 71.05 cm | 0.01 cm |

This demonstrates numerical agreement with independently captured electrical timing, not physical distance accuracy to 0.01 cm. The Caution state visible in the legacy capture is not evaluated against the final thresholds.

### Oscilloscope characterization

![Acquisition sequence](images/oscilloscope_acquisition.png)

*Five-ping acquisition; yellow is Trigger, cyan is Echo.*

![Trigger pulse](images/oscilloscope_trigger.png)

*Representative 10.20 µs Trigger pulse.*

![Echo pulse](images/oscilloscope_echo.png)

*Representative 1.780 ms Echo pulse.*

| Parameter | Measured value |
| --- | ---: |
| Development board supply | 3.315 V |
| Trigger duration | 10.20 µs |
| Representative Echo duration | 1.780 ms |
| Representative intra-burst ping period | 44.40 ms |
| Echo high-state voltage | 3.32–3.42 V |
| Echo maximum / minimum | 3.48 / −0.28 V |
| Echo rise / fall time | 17.20 / 11.20 ns |

![Echo rising edge](images/echo_rise.png)

![Echo falling edge](images/echo_fall.png)

*Connected Echo transitions measured at GPIO 18 using a compensated probe.*

The measured Trigger duration agrees with the nominal 10 µs setting. Using the measured supply as the GPIO reference, the report's referenced input limits are −0.30 V and 3.615 V. The observed Echo extrema leave margins of 20 mV and 135 mV, respectively, without accounting for measurement uncertainty. Functional operation does not establish electrical compliance across operating conditions.

### Trigger transient investigation

| Probe configuration | Maximum | Minimum |
| --- | ---: | ---: |
| Original ground with additional hookup wire | 4.62 V | −1.14 V |
| Direct board ground | 4.50 V | −0.96 V |
| Direct ground, 20 MHz bandwidth limit | 3.48 V | −0.12 V |

Observed extrema varied with grounding and bandwidth. Bandwidth limiting modifies the captured waveform and cannot establish absence of physical transients. Reported Trigger transition times below the nominal capability of the 50 MHz instrument were not treated as accurate physical rise/fall times. See report Appendix A5.6 and [Hardware](hardware.md).

## Static Measurement Testing

### Method

Four representative datasets were acquired with the transducer aimed at a concrete floor. The independently measured physical sensor-to-floor distance remained 78.75 inches (200.025 cm); ambient temperature was approximately 6.7 °C (44 °F). The mounting-height parameter was changed to simulate different water-level indications without moving the physical sensor or introducing water. This reduced manual setup and kept physical conditions consistent while gathering repeatability and classification data.

An effective measured distance of approximately 204 cm was used to select the configuration values. The independently measured 200.025 cm reference was retained for distance-error calculations. Each configuration was recorded for approximately two minutes.

| Test | Configured height (cm) | Target indication (cm) | Intended state |
| --- | ---: | ---: | --- |
| G1 | 208.0 | 4.0 | Normal |
| G2 | 215.5 | 11.5 | Caution |
| G3 | 227.0 | 23.0 | Warning |
| G4 | 244.0 | 40.0 | Danger |

Common acquisition parameters: five attempts, 500 ms target cycle, 30 ms timeout and 30 ms delay after each ping, 25–450 cm accepted distance, 343 m/s nominal sound speed, 115200 baud and enabled diagnostics. No additional smoothing or statistical outlier removal was applied.

### Results

| Metric | G1 | G2 | G3 | G4 |
| --- | ---: | ---: | ---: | ---: |
| Duration (s) | 124.93 | 129.08 | 126.05 | 123.05 |
| Completed cycles | 251 | 259 | 253 | 247 |
| Accepted pings (firmware counters) | 1,255 | 1,295 | 1,265 | 1,235 |
| Individual ping records analyzed | 1,255 | 1,294 | 1,265 | 1,235 |
| Mean distance (cm) | 204.040 | 204.029 | 203.993 | 203.986 |
| Signed distance error (cm) | +4.015 | +4.004 | +3.968 | +3.961 |
| Absolute percentage distance error (%) | 2.007 | 2.002 | 1.984 | 1.980 |
| Mean level (cm) | 3.960 | 11.471 | 23.007 | 40.014 |
| Minimum level (cm) | 3.86 | 11.36 | 22.92 | 39.95 |
| Maximum level (cm) | 4.04 | 11.86 | 23.38 | 40.10 |
| Peak-to-peak variation (cm) | 0.18 | 0.50 | 0.46 | 0.15 |
| Mean acquisition duration (ms) | 270.31 | 270.11 | 270.08 | 270.18 |
| Mean cycle-start interval (ms) | 499.72 | 500.30 | 500.19 | 500.22 |

The four datasets contained 1,010 completed cycles with 5,050 attempted and accepted pings according to firmware counters. All 1,010 cycles produced their intended warning classification. One incomplete G2 individual ping record was excluded from raw statistics (5,049 complete individual records).

![Static reported levels](images/combined_water_levels.png)

*Each configuration has an independent elapsed-time origin; dashed lines indicate final thresholds.*

### Median filtering effectiveness

The sample standard deviation and percentage reduction are:

$$
s=\sqrt{\frac{\sum_{i=1}^{n}(x_i-\bar{x})^2}{n-1}},\qquad R_{SD}=100\left(1-\frac{s_{filtered}}{s_{raw}}\right)
$$

| Test | Raw SD (cm) | Filtered SD (cm) | Reduction (%) |
| --- | ---: | ---: | ---: |
| G1 | 0.0428 | 0.0349 | 18.5 |
| G2 | 0.0779 | 0.0539 | 30.9 |
| G3 | 0.0710 | 0.0412 | 42.0 |
| G4 | 0.0510 | 0.0354 | 30.6 |

![Median filter comparison](images/median_filter_comparison.png)

*Individual versus median-filtered distance variability.*

The acquisition duration includes the five programmed delays but excludes sorting and logging. Mean cycle-start intervals stayed near the 500 ms target under these test conditions.

### Accuracy versus repeatability

Absolute percentage distance error uses the physical reference, not the simulated water depth:

$$
e_d=100\frac{|d_m-d_r|}{d_r}
$$

Mean distance exceeded the physical reference by about 4 cm (approximately 2%), despite low short-term variability. Median filtering improves repeatability but does not eliminate systematic error. The static test validates classification at representative indications and repeatability at one physical distance and temperature. It does not validate four independently measured physical water depths, exact threshold boundaries, or accuracy throughout the configured range.

## Dynamic Water-Level Testing

### Method

The AJ-SR04M was suspended over an outdoor container using an adjustable stand; water was introduced by garden hose. The physical sensor-to-bottom distance was approximately 64.8 cm. The configured mounting height of 67.5 cm compensated for the observed initial offset and established an approximately zero indication. This was an empirical zero adjustment, not multi-point calibration.

### Stepped filling

![Stepped filling](images/fill.png)

*Elapsed time begins with the first retained measurement because the initial recording was lost.*

Intermediate stabilization periods occurred near 11.5 and 22.6 cm; final reported level was approximately 31.5 cm.

### Continuous filling

![Continuous filling](images/fill_continuous.png)

*Reported level during continuous filling; dashed lines show warning thresholds.*

The recorded level rose from approximately zero to 31.9 cm over 466 s. Approximate crossings were Caution at 130 s, Warning at 220 s and Danger at 425 s. After filling ceased, the indicated level stabilized near 31.9 cm. Temporary downward deviations may have resulted from surface disturbance or unintended reflections, but these effects were not isolated.

| Physical comparison | Approximate value |
| --- | ---: |
| Initial sensor-to-bottom distance | 64.8 cm |
| Final sensor-to-water distance | 34.9 cm |
| Estimated final physical depth | 29.8 cm |
| Final reported level | 31.9 cm |
| Difference | +2.1 cm |

The displayed approximate distances subtract to 29.9 cm; the report estimates 29.8 cm. The 0.1 cm discrepancy is retained rather than implying greater precision in the physical references. The estimated physical depth remained below the Danger threshold while the indicated depth exceeded it. Reference measurements were approximate; this demonstrates tracking, not precise classification of physical hazard near a threshold.

## Sensor Fault Detection and Recovery

A target was moved inside the configured minimum 25 cm distance, then returned to the accepted range. Cycles 11–19 contained no accepted measurements: 45 rejected pings and nine consecutive Sensor Fault cycles. A Danger-to-Sensor Fault transition was recorded after cycle 12. Cycle 20 accepted all five pings and reported 35.52 cm (Danger), with a subsequent Sensor Fault-to-Danger transition. Recovery did not require restarting the controller.

The interval between the first fault-cycle start and the first recovered-cycle start was 4.500 s; it is not independently measured recovery latency. The test exercised below-range rejection, not every failure type.

## Network Interruption and Recovery Testing

Early testing identified a blocking network initialization that prevented local monitoring without connectivity. The initialization was revised to configure Blynk independently and initiate Wi-Fi association without waiting for completion.

The offline log contains two acquisition sequences; the second (cycles 3–38) is the selected offline sequence. It contains 36 completed cycles, all valid, with 35 consecutive 500 ms cycle-start intervals at the recorded resolution and no telemetry messages. Normal, Caution and Warning classifications were recorded.

A separate experiment interrupted and restored a mobile hotspot. The final publication before the gap was associated with cycle 35 (17.786 s); publication resumed following cycle 65 (32.847 s). There were 29 intervening acquisitions and a 15.061 s difference between associated cycle-start timestamps. This is not the exact outage duration or reconnection latency.

| Metric | Sensor fault | Offline sequence | Reconnection |
| --- | ---: | ---: | ---: |
| Completed cycles | 37 | 36 | 111 |
| Attempted pings | 185 | 180 | 555 |
| Accepted pings | 140 | 178 | 552 |
| Rejected pings | 45 | 2 | 3 |
| Valid cycles | 28 | 36 | 111 |
| Fault cycles | 9 | 0 | 0 |
| Mean cycle-start interval (ms) | 499.67 | 500.00 | 502.85 |
| Min / max interval (ms) | 424 / 564 | 500 / 500 | 499 / 739 |
| Publication messages | 18 | 0 | 40 |

All rejected pings in these selected sequences were below-range; none were timeout or above-range rejections.

### Missed temporary warnings

During the publication gap, cycles 59 and 62 reported 7.70 and 14.63 cm (Caution), respectively. Both returned to Normal before publication resumed; no corresponding publication or state-transition messages were recorded. After recovery, Normal-to-Caution and Caution-to-Warning transitions were recorded following cycles 87 and 97. Telemetry resumed without restarting the microcontroller.

The architecture supports continued local monitoring but does not guarantee complete remote warning delivery. Publication messages document firmware activity, not independent confirmation of cloud receipt.

## Environmental Temperature Simulation

### Model

The firmware assumes 343 m/s. The model approximates the speed of sound in dry air using $v(T)=331.3+0.606T$ in m/s, with temperature in °C. For true distance $d_{actual}$ and configured height $H$, the unclamped indicated level and signed error are:

$$
h_{indicated}=H-d_{actual}\frac{343}{v(T)}
$$

$$
e_h=d_{actual}\left(1-\frac{343}{v(T)}\right)
$$

Positive error means overestimation of water level. The simulation evaluates 0–40 °C at the three warning thresholds using the proposed 350 cm mounting height. It does not include humidity, alignment, surface conditions or other error sources.

![Temperature model](images/simulation.png)

*Analytical predictions of indication error before zero-level clamping; not measured results.*

At a true depth of 7.62 cm, the model predicts:

| Temperature | Unclamped error | Reported level after clamp | State |
| --- | ---: | ---: | --- |
| 0 °C | −12.09 cm | 0.00 cm | Normal |
| 40 °C | +12.08 cm | 19.70 cm | Warning |

At the static test temperature of approximately 6.7 °C, predicted sound speed is about 335.34 m/s and predicted indicated distance for the 200.025 cm reference is 204.59 cm (+4.57 cm). Measured means were 203.986–204.040 cm. Agreement in direction and magnitude supports temperature as a contributor, but it was not independently isolated. The higher proposed installation height increases the absolute temperature-dependent error.

Reference: [MIT OpenCourseWare, Physics of Sound](https://ocw.mit.edu/ans7870/21m/21m.380/s16/MIT21M_380S16_lec_slides.pdf).

## Integrated System Verification

| Verification area | Observed result |
| --- | --- |
| Electrical timing and numerical conversion | Five-ping sequence; agreement within 0.01 cm at displayed precision |
| Static distance accuracy and repeatability | Approximately 2% error at one physical distance; filtered SD 0.0349–0.0539 cm |
| Classification | 1,010 of 1,010 intended static classifications |
| Dynamic measurement | Stepped and continuous physical filling tracked |
| Local indication | Water level, warning state and sensor error demonstrated |
| Fault recovery | Nine fault cycles, followed by valid acquisition without restart |
| Offline and interrupted operation | Continued acquisition and resumed telemetry |
| Smartphone notification delivery | All four event types demonstrated |
| Distributed monitoring | Simultaneously connected Maine and Virginia devices; legacy thresholds on Virginia node |

The report's Figures A5.6–A5.9 document dashboard and notification evidence. Remaining validation includes boundary classification, calibration across the range, temperature compensation, proposed field-height performance, electrical/environmental reliability, freshness indication, event delivery and notification latency. See [Design Considerations](design-considerations.md).

## Experimental Data and Analysis Scripts

Original records and Python scripts are maintained in the [data directory](https://github.com/WizardInDminor/flood-detection/tree/main/data). Charts in this site are taken from the working report; the repository also holds generated chart versions under [images](https://github.com/WizardInDminor/flood-detection/tree/main/images).

| Dataset | File |
| --- | --- |
| Static G1 | [4cm_static.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/4cm_static.txt) |
| Static G2 | [11_5cm_static.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/11_5cm_static.txt) |
| Static G3 | [23cm_static.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/23cm_static.txt) |
| Static G4 | [40cm_static.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/40cm_static.txt) |
| Stepped fill | [fill.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/fill.txt) |
| Continuous fill | [fill_continuous.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/fill_continuous.txt) |
| Sensor fault | [sensor_fault_recovery.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/sensor_fault_recovery.txt) |
| Offline | [no_wifi_nonblocking.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/no_wifi_nonblocking.txt) |
| Reconnection | [wifi_discononect_recovery.txt](https://github.com/WizardInDminor/flood-detection/blob/main/data/wifi_discononect_recovery.txt) |

Install Matplotlib and run the existing tools from `data/`:

```bash
python -m pip install matplotlib
python plot_water_level.py fill_continuous.txt
python plot_water_level.py 4cm_static.txt 11_5cm_static.txt 23cm_static.txt 40cm_static.txt
python static_analysis.py 4cm_static.txt 11_5cm_static.txt 23cm_static.txt 40cm_static.txt
python temperature_simulation.py
```

`plot_water_level.py` matches cycle IDs to timestamps, plots reported levels without further filtering, uses NaN for invalid levels, and overlays the final thresholds. `static_analysis.py` calculates accepted-ping counts, distance error, reported-level statistics, SD reduction and acquisition duration; its fixed reference is 78.75 inches. Change that reference if analyzing a different setup. Recording durations, cycle-start interval statistics and integration counts are additionally documented in the report, not all output by that script. `temperature_simulation.py` models the unclamped error. These tools produce PNG and PDF outputs in the working directory (or alongside the input path for single-file level plots).

## Conclusion

The selected results establish feasibility of the prototype's principal functions while identifying significant limits on physical accuracy and warning reliability. They do not establish certified public life-safety performance.
