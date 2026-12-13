# Tier 2 implementation and test guide

Status: compiled and uploaded on the real UNO; serial telemetry, both dashboard pages, LED/buzzer controls, adjustable threshold, chart updates, statistics reset and manual validation tests passed on 13 December 2026. Remaining checks are listed below. This records implementation tests, not a guaranteed assignment grade.

## Files
- `arduino/Study_Desk_Monitor/Study_Desk_Monitor.ino`: updated sketch.
- `node-red/flows.json`: complete replacement export, including validation tests.
- `docs/tier2-guide.md`: setup, design decisions and physical test checklist.
- `docs/software-checks.md`: completed software checks and their limits.

The README and wiring document describe Tier 2. Final Tier 2 overview and close-up photographs are linked in wiring.md, alongside the earlier Tier 1 photographs.

## Wiring (disconnect USB first)
Existing DHT11 and LDR wiring stays unchanged. Breadboard power rails are unused.

| HC-SR04 pin | Connection | Wire used in this build |
| --- | --- | --- |
| VCC | Breadboard d10, on the same connected row as Arduino 5V | Blue |
| Trig | Arduino digital 7 | Yellow |
| Echo | Arduino digital 8 | Green |
| GND | Breadboard d21, on the same connected row as Arduino GND | Purple |

Add the **passive buzzer with a 220 Ω series resistor**:

| Part | Breadboard/Arduino connection |
| --- | --- |
| Buzzer + | e30 |
| Buzzer negative | e33 |
| 220 Ω resistor | a30 to a35 |
| D6 jumper | Arduino D6 to e35 |
| Ground jumper | b33 to a21 (shared Arduino GND row) |

This gives D6 → 220 Ω → buzzer + → buzzer negative → GND. Holes a–e on each numbered row are connected. The buzzer leads must occupy separate rows. See [wiring.md](wiring.md) for the full build.

Follow the printed pin labels rather than the module's viewing orientation.
The HC-SR04 Echo is connected directly to this 5 V UNO, not to a 3.3 V board.

## Install on the existing Windows project
1. Retain the known-working Tier 1 Git revision `138cd49` as a recovery point.
   Save any current README changes before copying files.
2. Copy the new sketch into the matching project Arduino folder. The `.ino`
   filename and its parent folder must both be `Study_Desk_Monitor`.
3. Stop Node-RED with Ctrl+C in its server terminal. This releases COM3.
4. Open the project sketch in Arduino IDE; select Arduino UNO and the actual
   serial port (previously COM3). Upload it.
5. Check Serial Monitor at 9600 baud; test distance with a flat object about
   10-50 cm from the sensor. Then close Serial Monitor to release the port.
6. Copy the supplied `flows.json` into the project's `node-red` directory.
7. With Node-RED still stopped, back up its runtime flow file once:

```cmd
copy "%USERPROFILE%\.node-red\flows.json" "%USERPROFILE%\.node-red\flows-tier1-backup.json"
```

8. Replace the runtime flow file with the prepared project export:

```cmd
copy /Y "C:\Users\tarik\Documents\StudyDeskProject\node-red\flows.json" "%USERPROFILE%\.node-red\flows.json"
```

9. Start Node-RED with `node-red`. Reload the editor and dashboard tabs to
   discard an old browser copy. Do not deploy an old open editor state.
10. Open `http://localhost:1880/dashboard/page1` and
    `http://localhost:1880/dashboard/analysis`.

The existing Dashboard 1.39.0 and serialport 2.1.1 nodes are sufficient.
No extra third-party nodes or new Arduino libraries are required.
Serial input and output share the same 9600/8N1 configuration. Input splits
on `\n`; output adds no automatic character because command payloads
already contain a newline. No actuator command is sent automatically on deploy.

## Behaviour
### Inputs and outputs
- DHT11 measures temperature/humidity; LDR measures light; HC-SR04 measures distance.
- The student confirmed that the HC-SR04 was not used in class.
- LED buttons send `LED=AUTO`, `LED=ON` or `LED=OFF` to the Arduino.
- Automatic mode turns the built-in LED on when the raw light is below the
  Arduino's current light threshold. Manual modes override the LED only;
  the dashboard still reports the light condition.
- Beep sends `BEEP`; the passive buzzer plays 1000 Hz for 200 ms.
- The threshold slider sends `LIGHT=0` through `LIGHT=1023` only on release.
- The applied threshold, LED mode and actual LED output state are returned
  by the Arduino, rather than inferred from the last button pressed.
- Settings reset to threshold 60 and automatic mode when the Arduino restarts.

### Serial protocol
One line approximately every two seconds:

```text
T=25.0;H=40.0;L=20;D=35.0;Q=60;M=0;E=1
```

T = degrees Celsius, H = relative humidity %, L = raw ADC, D = distance cm,
Q = applied light threshold, M = LED mode (0 automatic / 1 ON / 2 OFF),
E = actual LED state (0/1). D=-1.0 denotes an unknown distance, not zero.
No echo within 25 ms or a distance outside 2-400 cm produces unknown.
The dashboard displays an explicit unknown message and omits that chart point.
Temperature outside 0-50 C, humidity outside 0-100%, invalid ADC/threshold,
invalid mode/state, and malformed lines are discarded.
A DHT failure produces `ERROR=DHT11`, which is not treated as a measurement.
After six seconds without valid telemetry, a banner marks readings as stale.

Distance is derived from round-trip time: `distanceCm = durationUs * 0.0343 / 2`.
The speed-of-sound assumption is approximate. An object closer than 60 cm
is labelled nearby; that does not prove a person is studying.
Light voltage remains the nominal conversion `raw * 5 / 1023`, not lux.

### Statistics and reset
- Moving temperature average: last 10 available valid readings.
- Maximum temperature: since statistics reset or Node-RED restart.
- Population temperature standard deviation: latest 60 valid samples.
  This measures variability; it is not a calibrated comfort rating.
- Low-light percentage: fraction of those 60 samples below their applied
  threshold at measurement time. This is a sample percentage, not exact
  elapsed time. Changing the threshold does not reclassify old samples.
- Before 60 readings arrive, calculations use the available readings. At the
  normal interval the full window covers about two minutes; gaps extend it.
- Reset all statistics immediately clears the two windows and maximum.
  The next measurement starts a new statistics period. Charts and Arduino
  settings are deliberately retained.
- All history and statistics are in memory, not persistent logging.

## Acceptance checklist — updated after physical tests
- [x] Arduino IDE compiles for UNO and uploads successfully.
- [x] Real T/H/L telemetry reaches the dashboard; moving an object changes D. Earlier Tier 1 light and DHT tests also passed.
- [ ] No valid echo displays Unknown rather than nearby/zero.
- [x] Both dashboard pages render correctly, including custom CSS.
- [x] Automatic LED and warning respond to light conditions (Tier 1 cover/uncover test; Tier 2 adjustable-threshold test).
- [x] LED ON and OFF buttons force the physical built-in LED state.
- [x] Automatic button restores sensor-driven behaviour.
- [x] Beep button produces a short physical sound from the passive buzzer.
- [x] Moving the threshold changes returned Q and the automatic LED boundary.
- [ ] Reconnecting the dashboard does not replay a beep or override settings.
- [x] All four charts receive real data, with visible distance changes.
- [ ] Physical no-echo case leaves no false distance chart point.
- [x] Average, maximum, standard deviation and low-light percentage update.
- [x] Reset clears statistics and starts a fresh window on the next sample.
- [x] Validation Tests reject invalid humidity, format and distance; valid and
      unknown-distance examples work without affecting the live dashboard.
- [ ] Disconnecting USB makes the sensor banner report stale data.
- [ ] Final README, wiring/photos, reflection and video match the tested build.

Unchecked items remain pending. A simulated unknown-distance message passed, but that alone does not establish real no-echo behaviour. Compare the finished submission with the assignment rubric; selecting Tier 2 describes the intended implementation, not a guaranteed grade.

## Recovery
If needed, stop Node-RED and restore the backed-up runtime file:

```cmd
copy /Y "%USERPROFILE%\.node-red\flows-tier1-backup.json" "%USERPROFILE%\.node-red\flows.json"
```

Restore the Tier 1 sketch and project flow from Git revision `138cd49` using
copies, preserving any later documentation work. Upload the Tier 1 sketch,
restart Node-RED, then reload browser tabs. The added HC-SR04/buzzer can be
removed with USB disconnected.

## Primary technical references
- https://dashboard.flowfuse.com/nodes/widgets/ui-button
- https://dashboard.flowfuse.com/nodes/widgets/ui-slider
- https://dashboard.flowfuse.com/nodes/widgets/ui-template
- https://docs.arduino.cc/language-reference/en/functions/advanced-io/pulseIn/
- https://docs.arduino.cc/language-reference/en/functions/advanced-io/tone/

ChatGPT assisted with this update. The student must perform physical testing
and be able to explain and modify the code during the defence.
