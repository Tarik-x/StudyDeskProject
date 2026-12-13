# Study Desk Monitor

## Concept
A desk monitor for students that measures temperature, humidity, ambient light and the distance to a nearby object. An Arduino UNO reads a DHT11 module, an LDR voltage divider and an HC-SR04 ultrasonic sensor. Its built-in LED provides a low-light alert.

Readings travel over USB serial to a Node-RED dashboard with live measurements, history charts and statistics. The dashboard can control the LED, request a short buzzer sound and change the light threshold. Distance indicates a nearby object; it does not prove that someone is studying.

## Target and Status
Tier 2 implementation. The hardware, both dashboard pages, LED and buzzer controls, adjustable light threshold, statistics reset and manual validation tests have been tested. Final demonstration video and submission review are still pending. See [test results and remaining checks](docs/software-checks.md).

## Hardware
- Arduino UNO R3.
- DHT11 temperature and humidity module.
- LDR and 1 kΩ resistor.
- HC-SR04 ultrasonic distance sensor.
- Built-in LED and passive buzzer with a 220 Ω series resistor.
- Breadboard, jumper wires and USB cable.

See [wiring and hardware photographs](docs/wiring.md). The breadboard power rails are unused.

## Project Files
- `arduino/Study_Desk_Monitor/Study_Desk_Monitor.ino`: Arduino program.
- `node-red/flows.json`: application and separate validation flow.
- `docs/wiring.md`: connections and photographs.
- `docs/tier2-guide.md`: installation, behaviour and acceptance checklist.
- `docs/software-checks.md`: software checks and physical test results.
- `tests/logic.test.js`: JavaScript and flow checks.
- `tests/arduino.test.cpp` and `tests/stubs/DHT.h`: host C++ checks with mocked hardware.

## Features
- Temperature, humidity, raw light, approximate light voltage and distance readings.
- Automatic low-light LED, with manual ON/OFF override.
- Dashboard buzzer button: 1000 Hz tone for 200 ms.
- Adjustable light threshold from 0 to 1023; default 60.
- Feedback showing the Arduino's applied threshold, LED mode and actual LED state.
- Two dashboard pages with shared custom CSS.
- Four history charts: temperature, humidity, light and distance.
- Moving average, maximum, temperature variability and low-light sample percentage.
- Statistics reset, incoming-message validation and a stale-data indicator.

## Setup
### Arduino
1. Follow [wiring.md](docs/wiring.md), with USB disconnected while wiring.
2. Install Arduino IDE and the Adafruit DHT sensor library, including Adafruit Unified Sensor.
3. Open `arduino/Study_Desk_Monitor/Study_Desk_Monitor.ino`.
4. Stop Node-RED to release the serial port. Select Arduino UNO and the correct port; this build uses COM3.
5. Upload the program. Serial Monitor can check readings at 9600 baud.
6. Close Arduino IDE before starting Node-RED so it releases COM3.

### Node-RED
1. Install Node.js and Node-RED. The Windows build was tested with Node-RED 5.0.10.
2. Start `node-red` and open `http://localhost:1880`.
3. Under Manage palette, install `@flowfuse/node-red-dashboard` (tested 1.39.0) and `node-red-node-serialport` (tested 2.1.1).
4. On a fresh setup, import `node-red/flows.json`. For an existing installation, use the backup/replacement steps in [tier2-guide.md](docs/tier2-guide.md) to avoid duplicate flows.
5. Select the correct shared serial-port configuration for input and output: 9600 baud, 8 data bits, no parity, 1 stop bit; ASCII input split on `\n` (a newline). Do not add an extra output terminator: command payloads already end with a newline.
6. Deploy, then open the two pages:
   - [Live and Controls](http://localhost:1880/dashboard/page1)
   - [Statistics and History](http://localhost:1880/dashboard/analysis)

Keep Node-RED running. Valid readings normally arrive approximately every two seconds. Only one application can own COM3 at a time.

## Serial Protocol
One measurement per line:

```text
T=25.8;H=32.0;L=124;D=35.0;Q=60;M=0;E=0
```

| Field | Meaning and accepted values |
| --- | --- |
| T | Temperature, 0–50 °C |
| H | Relative humidity, 0–100% |
| L | Raw light ADC, integer 0–1023 |
| D | Distance, 2–400 cm; -1.0 means unknown |
| Q | Applied light threshold, integer 0–1023 |
| M | LED mode: 0 automatic, 1 ON, 2 OFF |
| E | Actual LED state: 0 OFF, 1 ON |

Malformed or out-of-range messages are discarded. Unknown distance becomes `distanceCm: null` and is omitted from the distance chart. A failed DHT read emits `ERROR=DHT11`, which is not a measurement. After more than six seconds without valid telemetry, the dashboard marks readings as stale; previous displayed values remain visible.

Commands end with a newline: `LED=AUTO`, `LED=ON`, `LED=OFF`, `BEEP`, and `LIGHT=n` (integer 0–1023). Arduino restart restores automatic mode and threshold 60. The low-light warning remains sensor-based even when the LED is manually overridden.

## Calculations
Approximate divider voltage: `lightRaw * 5.0 / 1023`, rounded to two decimals. This assumes a nominal 5 V ADC reference and is not illuminance in lux.

Distance: `echoDurationUs * 0.0343 / 2`. The division by two accounts for the outward and return journey. No echo within 25 ms or an out-of-range result gives unknown. A valid distance below 60 cm is labelled as an object nearby.

| Statistic | Definition |
| --- | --- |
| Average Temperature | Mean of the last 10 available valid temperatures |
| Maximum Temperature | Highest valid temperature since statistics reset or initialization |
| Temperature variability | Population standard deviation of the last 60 available valid temperatures |
| Low-light samples | Percentage of the last 60 available valid samples below their threshold at measurement time |

Before a window fills, calculations use available samples. Sixty samples normally cover about two minutes; gaps extend that period. Changing the threshold does not reclassify old samples. Reset clears statistics, including the maximum, and starts a fresh window; it retains chart history and Arduino settings. Statistics also reset when their context is initialized, such as a Node-RED restart. Measurements are not stored persistently.

## Tests
Physical tests confirmed serial telemetry, changing distance readings, dashboard gauges and four charts, LED ON/OFF/automatic control, a short buzzer beep, threshold changes and returned settings, and statistics reset. The Validation Tests flow accepted valid and unknown-distance messages, rejected invalid humidity/format/distance, and still accepted a valid message after invalid input.

The manual validation flow is separate from the live dashboard and physical outputs. Automated logic and simulated host C++ tests are also included; their scope and limitations are documented in [software-checks.md](docs/software-checks.md).

## Limitations and Further Work
- Light and distance readings depend on the sensor, placement and environment.
- The ultrasonic sensor detects reflecting objects, not a person's identity or study activity.
- The low-light sample percentage is not an exact percentage of elapsed time.
- History, statistics and Arduino control settings are not saved permanently.
- Another computer may use a different serial port.
- Physical no-echo handling, USB-disconnection status and dashboard-reconnect behaviour still need explicit acceptance checks.
- A sound sensor is a possible future extension; none is used in this build.
- Demonstration video and final submission checks are pending.

## Reflection
Before this project, I did not know how to build an Arduino system like this. I have now connected sensors, tested their readings and displayed the measurements in Node-RED. I also extended the project with ultrasonic distance measurement and dashboard commands for the LED, buzzer and light threshold.

So far, I have not found one implementation step particularly difficult. My next challenge is to understand the Arduino and Node-RED code well enough to explain it independently during the defence. I used ChatGPT for guidance and explanations, and I still need to strengthen my understanding of the code.

With more time, I would add a sound sensor to help indicate whether the environment is quiet enough for studying. This would add a noise-related input to the current light, temperature, humidity and distance measurements.

## Tools and Sources
- Course materials by Anthony Coppens.
- Arduino IDE, Adafruit DHT sensor library and Adafruit Unified Sensor.
- Node-RED, FlowFuse Dashboard and Node-RED serial port nodes.
- Technical documentation links in [tier2-guide.md](docs/tier2-guide.md).
- ChatGPT for step-by-step guidance, code assistance, explanations, test preparation and documentation drafting. Physical checks were performed by the student.
