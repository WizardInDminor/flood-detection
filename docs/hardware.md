# Hardware

## Overview

The reference prototype integrates an ESP32 ESP-WROOM-32 development board, a waterproof ultrasonic probe/module and a 128 × 64 SH1106 I2C OLED. The team operated JSN-SR04T and AJ-SR04M modules with the same Trigger/Echo acquisition logic. Detailed static, dynamic and electrical characterization used the AJ-SR04M; comparative performance of the sensor models was not systematically evaluated.

![Reference interfaces and wiring diagram](images/wiring-reference.png)

*Reference design, not the direct 3.3 V configuration described below.*

## Reference 5 V configuration

The original design uses a 5 V sensor supply and a 1 kΩ upper / 2 kΩ lower Echo divider. The sensor Trigger is driven from GPIO 5; the divider output connects to GPIO 18. All components share ground. Verify the actual sensor supply and Echo level before connecting the ESP32.

![Reference schematic](images/schematic.png)

*Reference electrical schematic retained from Appendix A2.1. Sensor labels and power arrangements reflect that design revision.*

![Reference bill of materials](images/bom.png)

*Reference BOM; individual prototypes used variations described below.*

For a nominal 5 V Echo:

$$
V_{out}=V_{in}\frac{R_2}{R_1+R_2}=5\frac{2000}{3000}=3.33\text{ V}
$$

With ±5% resistor tolerances, the maximum output for a fixed 5 V input is $5(2100)/(950+2100)\approx3.44$ V. This does not include supply variation or transients. Never directly connect a 5 V Echo signal to ESP32 GPIO.

## Characterized 3.3 V configuration

The detailed experiments used the AJ-SR04M powered from the ESP32 board's regulated 3.3 V output. Echo connected directly to GPIO 18. The same divider would attenuate a nominal 3.3 V Echo to 2.20 V, below the nominal ESP32 minimum logic-high input of $0.75(3.3)=2.475$ V. The divider was therefore omitted in this characterized configuration only.

| Device | Signal | Connection |
| --- | --- | --- |
| AJ-SR04M | VCC | 3V3 |
| AJ-SR04M | GND | GND |
| AJ-SR04M | TRIG | GPIO 5 |
| AJ-SR04M | ECHO | GPIO 18 |
| SH1106 | VCC | 3V3 |
| SH1106 | GND | GND |
| SH1106 | SDA | GPIO 21 |
| SH1106 | SCL | GPIO 22 |

The characterized supply measured 3.315 V; observed Echo extrema were −0.28 and 3.48 V. The limited voltage margins and probe-dependent Trigger transients require further characterization. Direct connection is not a blanket recommendation for every sensor variant. See [Electrical Signal Verification](testing.md#electrical-signal-verification).

## Reserved outputs

| Output | GPIO | Status |
| --- | ---: | --- |
| Buzzer | 25 | Reserved |
| Green LED | 26 | Reserved |
| Amber LED | 27 | Reserved |
| Red LED | 14 | Reserved |
| Error LED | 13 | Reserved |

These pins appear in `config.h` but the current application does not drive them as alert outputs. Verify electrical requirements and add appropriate current limiting or drivers before implementing these features.

## Installation geometry

The sensor is aimed perpendicular to the expected water surface, with an unobstructed acoustic path. Electronics other than the waterproof probe require environmental protection. The prototype used breadboard wiring; long-term enclosure and mechanical durability were not validated.

The proposed 350 cm mounting height was selected to reduce accessibility and tampering. The firmware uses $L=\max(0,H-d)$ for a valid distance. At 350 cm the accepted 25–450 cm measured-distance range gives a maximum reportable level of 325 cm. An excessively close surface may cause Sensor Fault rather than Danger. These are configured limits, not validated range specifications for every sensor variant.

| Parameter | Configured value |
| --- | ---: |
| Proposed field mounting height | 350 cm |
| Minimum accepted distance | 25 cm |
| Maximum accepted distance | 450 cm |

Experimental mounting-height parameters varied and do not always equal the independently measured physical reference. See [Testing](testing.md). Accurate installation requires measuring the zero-water reference and validating calibration; increasing height also increases temperature-dependent absolute measurement error.

[ESP32 datasheet](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.html)
