\# Wiring — Study Desk Monitor



Disconnect USB power before changing any wiring.



\## LDR voltage divider



```mermaid

flowchart TD

&#x20;   V\["Arduino 5V"] --- L\["LDR"]

&#x20;   L --- J(("Junction"))

&#x20;   J --- A\["Arduino A0"]

&#x20;   J --- R\["1 kΩ resistor"]

&#x20;   R --- G\["Arduino GND"]

```



The LDR connects between 5V and A0.

The 1 kΩ resistor connects between A0 and GND.

In this arrangement, the ADC reading decreases when the LDR is covered.



\## DHT11 module



| Module pin | Arduino connection |

|---|---|

| S / Signal | Digital pin 2 |

| VCC / + | 5V |

| GND / - | GND |



Follow the module's printed pin labels rather than its viewing orientation.

Both sensors share the Arduino's 5V supply and GND.

The breadboard power rails are not used in this build.



\## Output and communication



\- Built-in LED: ON when lightRaw < 60; OFF when lightRaw >= 60.

\- USB serial: 9600 baud, 8 data bits, no parity, 1 stop bit.

\- One sensor message approximately every 2 seconds.

\- Message format: T=25.6;H=30.0;L=117

\- Approximate voltage: lightRaw × 5.0 / 1023.

\- Voltage is the divider output voltage, not a lux measurement.



\## Hardware photographs



!\[Hardware overview](hardware-overview.jpg)



!\[Hardware close-up](hardware-closeup.jpg)

