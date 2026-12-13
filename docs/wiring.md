# Wiring — Study Desk Monitor

Disconnect USB power before changing wiring. Follow printed sensor pin labels. The breadboard power rails are unused. Within each numbered row, holes a–e are connected; f–j form a separate connected group across the centre gap.

## LDR voltage divider
The LDR connects from 5 V to the A0 junction. A 1 kΩ resistor connects from that junction to GND. Covering the LDR decreases the raw reading.

| Component or jumper | Connection in this build |
| --- | --- |
| LDR | a10 to a15 |
| 1 kΩ resistor | b15 to b21 |
| Arduino 5 V | e10 |
| Arduino A0 | e15 |
| Arduino GND | e21 |

Rows 10, 15 and 21 therefore provide 5 V, the A0 signal junction and GND respectively, on the a–e side.

## DHT11 module

| Module pin | Connection |
| --- | --- |
| S / Signal | Arduino D2 |
| VCC / + | c10, shared 5 V row |
| GND / - | c21, shared GND row |

Use the module's labels rather than its viewing orientation.

## HC-SR04 ultrasonic sensor

| Sensor pin | Connection | Wire colour used |
| --- | --- | --- |
| VCC | d10, shared 5 V row | Blue |
| Trig | Arduino D7 | Yellow |
| Echo | Arduino D8 | Green |
| GND | d21, shared GND row | Purple |

Point the two round transducers toward the object. This build uses a 5 V UNO; do not assume the same direct Echo connection is suitable for a 3.3 V board.

## Passive buzzer and 220 Ω series resistor

| Component or jumper | Connection |
| --- | --- |
| Buzzer positive (+) lead | e30 |
| Buzzer negative lead | e33 |
| 220 Ω resistor | a30 to a35 |
| Arduino D6 jumper | e35 |
| Ground jumper | b33 to a21 |

The electrical path is Arduino D6 → 220 Ω resistor → buzzer positive → buzzer negative → Arduino GND. Row 35 connects D6 to the resistor, row 30 connects the resistor to the positive lead, and row 33 connects the negative lead to ground. Use free holes on these same connected rows if the buzzer body blocks access. The resistor is in series; do not bypass it.

## Built-in LED and serial communication
The built-in LED needs no external wiring. In automatic mode it turns on when `lightRaw < lightThreshold`; the default threshold is 60. Dashboard ON/OFF commands override it until automatic mode is restored.

USB serial uses 9600 baud, 8 data bits, no parity and 1 stop bit. A sample line is:

```text
T=25.8;H=32.0;L=124;D=35.0;Q=60;M=0;E=0
```

See the [README](../README.md) for field definitions and control commands.

## Hardware photographs
The final Tier 2 build is shown below, followed by the earlier Tier 1 photographs for comparison. Photographs supplement the connection tables; some connections are obscured by components or wires.

### Final Tier 2 build

![Tier 2 hardware overview](tier2-overview.webp)

![Tier 2 hardware close-up with buzzer and series resistor](tier2-closeup.webp)

### Earlier Tier 1 build

![Tier 1 hardware overview](hardware-overview.jpg)

![Tier 1 hardware close-up](hardware-closeup.jpg)
