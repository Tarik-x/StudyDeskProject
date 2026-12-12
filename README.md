\# Study Desk Monitor



\## Concept

A desk monitor for students that measures temperature, humidity

and ambient light. An Arduino UNO reads a DHT11 module and an

LDR voltage divider. Its built-in LED turns on when the light

reading falls below a threshold.



Sensor readings travel over USB serial to Node-RED. A dashboard

shows live measurements, history charts, temperature statistics

and a low-light warning.



\## Target

Tier 1.



The hardware and dashboard are working. Final documentation,

demonstration video and submission checks are still in progress.



\## Hardware

\- Arduino UNO R3

\- DHT11 temperature and humidity module

\- LDR and 1 kΩ resistor

\- Built-in LED

\- Breadboard, jumper wires and USB cable



See \[wiring and hardware photographs](docs/wiring.md).



\## Project Files

\- `arduino/Study\_Desk\_Monitor/Study\_Desk\_Monitor.ino`: Arduino program

\- `node-red/flows.json`: Node-RED application and validation tests

\- `docs/wiring.md`: wiring diagram and connection details

\- `docs/hardware-overview.jpg`: hardware overview

\- `docs/hardware-closeup.jpg`: hardware close-up



\## Implemented Features

\- Temperature and humidity measurements from the DHT11.

\- Ambient light measurement from the LDR.

\- Built-in LED alert when `lightRaw < 60`.

\- USB serial communication at 9600 baud.

\- Validation and parsing of incoming sensor messages.

\- Invalid messages ignored.

\- Dashboard gauges for temperature, humidity, raw light and voltage.

\- History charts for temperature, humidity and light.

\- Average of the last 10 available temperature readings.

\- Maximum temperature since the statistics context was initialized.

\- Dashboard warning when `lightRaw < 60`.



\## Setup



\### Arduino

1\. Follow `docs/wiring.md`, with USB disconnected while wiring.

2\. Install Arduino IDE and the Adafruit DHT sensor library,

&#x20;  including its Adafruit Unified Sensor dependency.

3\. Open `arduino/Study\_Desk\_Monitor/Study\_Desk\_Monitor.ino`.

4\. Connect the Arduino and select Arduino UNO and its serial port.

&#x20;  The tested port was COM3.

5\. Upload the program.

6\. To check the output, open Serial Monitor at 9600 baud.

7\. Close Serial Monitor before connecting Node-RED to the port.



\### Node-RED

1\. Install Node.js and Node-RED.

2\. Start Node-RED with `node-red` in a terminal.

3\. Open `http://localhost:1880`.

4\. Under Manage palette, install:

&#x20;  - `@flowfuse/node-red-dashboard` — tested version 1.39.0

&#x20;  - `node-red-node-serialport` — tested version 2.1.1

5\. Import `node-red/flows.json`.

6\. Open the Arduino Sensor Data node and select the correct port.

7\. Configure 9600 baud, 8 data bits, no parity and 1 stop bit.

&#x20;  Split incoming data on `\\n` and deliver ASCII strings.

8\. Deploy the flow.

9\. Open `http://localhost:1880/dashboard/page1`.



Keep Node-RED running while using the dashboard.

The Arduino sends readings approximately every two seconds.



\## Serial Format

One message per line:



```text

T=25.6;H=30.0;L=117

```



\- `T`: temperature in degrees Celsius.

\- `H`: relative humidity in percent.

\- `L`: raw 10-bit ADC reading, from 0 to 1023.



The parser checks the message format and accepts temperature

from 0–50 °C, humidity from 0–100% and light from 0–1023.

Messages that fail validation are discarded.



\## Light Voltage Conversion

The approximate divider output voltage is:



```text

voltage = lightRaw × 5.0 / 1023

```



This assumes a nominal 5 V ADC reference. The displayed value

is rounded to two decimal places. It is an approximate voltage,

not a calibrated measurement of illuminance in lux.



\## Statistics

\- \*\*Average Temperature (last 10):\*\* a moving average that reduces

&#x20; short-term fluctuations. Before 10 readings are available, it

&#x20; uses the readings received so far.

\- \*\*Maximum Temperature:\*\* the highest valid temperature received

&#x20; since the statistics context was initialized, useful for

&#x20; spotting temperature peaks.



Statistics use memory context and reset when Node-RED restarts.

The application does not implement persistent measurement storage.



\## Tests Performed

\- Both sensors tested individually and together.

\- Serial readings checked in Arduino Serial Monitor.

\- Live Arduino readings displayed in Node-RED.

\- Covering the LDR produced the dashboard low-light warning

&#x20; and turned on the built-in LED.

\- Uncovering the LDR cleared the warning and turned off the LED.

\- Temperature average and maximum checked using sample readings.

\- All three history charts checked with incoming readings.



The separate Validation Tests flow checks:

\- Valid message: produces a parsed measurement object.

\- Humidity of 150%: produces no output.

\- Non-numeric temperature: produces no output.

\- A valid message after an invalid one: still produces output.



These are manually triggered tests, not an automated test suite.



\## Limitations and Further Work

\- The light threshold is fixed at 60 ADC counts.

\- Light readings depend on the sensor, resistor and environment.

\- Dashboard history and statistics are not saved permanently.

\- The USB serial port may need changing on another computer.

\- Final demonstration video and submission review are pending.



\## Tools and Sources

\- Course materials by Anthony Coppens.

\- Arduino IDE.

\- Adafruit DHT sensor library and Adafruit Unified Sensor.

\- Node-RED.

\- FlowFuse Dashboard.

\- Node-RED serial port nodes.

\- ChatGPT for step-by-step guidance, code assistance,

&#x20; explanations and documentation drafting.

