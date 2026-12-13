# Software and physical checks — Tier 2

Checked with Node.js 24.24.0, Node-RED 5.0.10 and FlowFuse Dashboard 1.39.0.
Preparation checks below are separate from physical tests performed by the student on 13 December 2026.

## Completed
- 201 JavaScript and flow assertions: strict telemetry format, upper/lower
  bounds, malformed input, unknown distance, voltage conversion, threshold
  equality, window eviction, known standard deviation/percentages, reset,
  command whitelist/newline framing, feedback, unique IDs, wire/config
  references and isolation of test inputs from live sensors/physical outputs.
- Arduino sketch compiled as host C++ with mocked Arduino/DHT functions;
  simulated checks cover invalid/overlong commands, valid commands, LED
  modes, threshold bounds, echo timeout/out-of-range, beep parameters,
  serial line format and command processing between scheduled readings.
  This is not a build for the AVR/UNO target or a test of the DHT library.
- A temporary simulation copy loads in Node-RED 5.0.10 / Dashboard 1.39.0.
  Simulated telemetry was parsed by the running flow, and both dashboard
  routes returned HTTP 200. Serial nodes are replaced only in that simulation,
  not in the delivered flow. Actual serial transport and hardware have not
  been tested here.

## Physical tests completed on the student's computer
- Arduino UNO compilation and upload succeeded: 7,788 bytes of program storage and 351 bytes of global dynamic memory.
- COM3 opened in Node-RED at 9600 baud / 8N1 after closing Arduino IDE. A port-access conflict was resolved by releasing the port and restarting Node-RED.
- Extended T/H/L/D/Q/M/E telemetry was visible in Serial Monitor and parsed into the live dashboard.
- Moving an object changed the ultrasonic distance reading and the distance-history chart.
- Serial commands controlled the built-in LED and produced a short buzzer sound.
- Dashboard LED ON/OFF/Automatic and Beep controls operated the physical outputs.
- Increasing the light threshold to about 200 with raw light around 121 switched the automatic LED and warning on; restoring 60 cleared them. Applied-settings feedback changed accordingly.
- Both dashboard pages rendered with shared styling; all four history charts received readings.
- Average, maximum, variability and low-light percentage displayed values. Reset restarted the statistics sample counter; the screenshot then showed 14/60, with chart history retained.
- Manual Validation Tests: valid input accepted; humidity 150%, non-numeric temperature and invalid distance rejected; unknown-distance input accepted with `distanceCm: null`; valid input after rejected messages still accepted.

These observations establish the tested UI and hardware behaviours. Screenshots alone do not independently verify every statistical formula; the known-value logic assertions cover those calculations.

Final Tier 2 overview and close-up photographs have also been added to the wiring document.

## Still pending
- Physical no-echo/unknown-distance display and corresponding chart omission.
- Dashboard reconnect without replaying a beep or changing Arduino settings.
- USB disconnection causing a stale-data indication.
- Demonstration video and submission review.

The included host C++ checks use mocked hardware and are separate from the successful real UNO build. Browser rendering was not tested in the preparation environment; it was subsequently checked on the student's computer.

## Reproduce the included checks
```sh
node tests/logic.test.js
g++ -std=c++11 -Wall -Wextra -I tests/stubs tests/arduino.test.cpp -o /tmp/study-desk-test
/tmp/study-desk-test
```
Run these from the project root on a machine with Node.js and g++.
