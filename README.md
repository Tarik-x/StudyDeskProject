\# Study Desk Monitor



\## Concept

A desk monitor for students that measures temperature, humidity

and ambient light. The Arduino turns on its built-in LED when

the light reading falls below a threshold.



A Node-RED dashboard is planned to display live readings,

history, statistics and alerts.



\## Target

Tier 1. Work in progress.



\## Hardware

\- Arduino UNO R3

\- LDR and 1 kOhm resistor

\- DHT11 sensor module

\- Built-in LED

\- Breadboard and jumper wires



\## Current Status

\- Both sensors tested individually.

\- Combined Arduino program tested.

\- Low-light LED alert tested.

\- Serial output working at 9600 baud.

\- Node-RED dashboard not implemented yet.



\## Serial Format

One message per line:

T=29.4;H=40.0;L=107



T: temperature in degrees Celsius.

H: relative humidity in percent.

L: raw analog reading from 0 to 1023.



\## Tools and Sources

\- Course materials by Anthony Coppens.

\- Arduino IDE.

\- Adafruit DHT sensor library.

\- ChatGPT for step-by-step guidance and code explanations.

