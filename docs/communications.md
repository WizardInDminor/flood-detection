# Communications

## Interfaces

| Interface | Application |
| --- | --- |
| Digital GPIO | Ultrasonic Trigger and Echo |
| I2C | SH1106 OLED |
| UART/serial | Diagnostics at 115200 baud |
| Wi-Fi | ESP32 network association |
| Blynk | Cloud telemetry and warning events |

## Ultrasonic sensor interface

Trigger (GPIO 5) initiates a measurement with a nominal 10 µs pulse. Echo (GPIO 18) carries a pulse whose width represents acoustic round-trip travel. This is a pulse-timing interface, not a conventional serial data protocol. The appropriate Echo conditioning depends on the sensor's actual output voltage; see [Hardware](hardware.md).

Five Trigger/Echo sequences are attempted per acquisition, with a programmed 30 ms delay after each attempt. The firmware converts pulse duration to distance, validates and filters samples. See [Firmware](firmware.md).

## OLED I2C communication

The SH1106 display uses hardware I2C through U8g2, with SDA on GPIO 21 and SCL on GPIO 22. A preliminary logic analyzer capture verified communication at address `0x3C` following a five-ping acquisition sequence. The display is refreshed from the cached level, not a separate measurement.

## Serial communication

The USB-connected serial interface provides startup messages, per-ping diagnostic records, acquisition summaries, reported water levels, warning states and telemetry activity. Set the serial monitor to 115200 baud. Structured records support Python analysis and correlation with independent electrical measurements; see [Firmware](firmware.md#structured-diagnostics).

## Wi-Fi communication

The ESP32 operates in station mode on a compatible 2.4 GHz Wi-Fi network. `Blynk.config()` configures authentication separately from network association. `WiFi.setAutoReconnect(true)` enables reconnection, and `WiFi.begin()` initiates association without requiring completion before the main loop. `Blynk.run()` is serviced only when Wi-Fi reports connected.

## Remote communication

V0 carries numeric water level in centimeters and V1 carries a state string. The main loop targets one publication per second. If Blynk is disconnected, publication is skipped. No local queue or delayed retransmission is implemented. See [Telemetry](telemetry.md) for event behavior and configuration.

```mermaid
flowchart LR
    A[Ultrasonic sensor] -->|Trigger and Echo| B[ESP32]
    B -->|I2C| C[OLED]
    B -->|Serial| D[Diagnostic terminal]
    B -->|Wi-Fi| E[Local network]
    E --> F[Blynk cloud]
    F --> G[Dashboard and notifications]
```

## Verification and recovery

Logic analyzer calculations agreed with corresponding firmware distance and level output within 0.01 cm at displayed precision. Oscilloscope measurements characterized pulse duration and electrical signal levels. This validates the conversion and interface behavior, not absolute physical accuracy at that precision.

Network testing demonstrated continued acquisition during offline operation and interruption, followed by resumed telemetry without restarting the ESP32. Temporary warning states were not preserved during the publication gap. See [Electrical Signal Verification](testing.md#electrical-signal-verification) and [Network Interruption and Recovery Testing](testing.md#network-interruption-and-recovery-testing) for measured results and limitations.
