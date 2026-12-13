#include <DHT.h>
#include <stdlib.h>
#include <string.h>

const byte lightPin = A0;
const byte dhtPin = 2;
const byte trigPin = 7;
const byte echoPin = 8;
const byte buzzerPin = 6;  // Passive piezo buzzer, negative lead to GND.
const unsigned long sampleInterval = 2000;

DHT dht(dhtPin, DHT11);
int lightThreshold = 60;
byte ledMode = 0;  // 0 = automatic, 1 = forced ON, 2 = forced OFF.
unsigned long lastSample = 0;
char commandBuffer[32];
byte commandLength = 0;
bool discardCommand = false;

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(trigPin, LOW);
  dht.begin();
}

void loop() {
  // Process commands between measurements, without a two-second delay().
  readCommands();
  int lightRaw = analogRead(lightPin);
  updateLightAlert(lightRaw);

  unsigned long now = millis();
  if (now - lastSample >= sampleInterval) {
    lastSample = now;
    float distance = readDistanceCm();
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("ERROR=DHT11");
    } else {
      printReadings(temperature, humidity, lightRaw, distance);
    }
  }
}

// Read one bounded command per newline. Discard overlong lines completely.
void readCommands() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (!discardCommand && commandLength > 0) {
        commandBuffer[commandLength] = '\0';
        applyCommand(commandBuffer);
      }
      commandLength = 0;
      discardCommand = false;
    } else if (!discardCommand) {
      if (commandLength < sizeof(commandBuffer) - 1) {
        commandBuffer[commandLength++] = c;
      } else {
        discardCommand = true;
      }
    }
  }
}

// Accept only complete commands; malformed input must not change outputs.
void applyCommand(const char *command) {
  if (strcmp(command, "LED=AUTO") == 0) ledMode = 0;
  else if (strcmp(command, "LED=ON") == 0) ledMode = 1;
  else if (strcmp(command, "LED=OFF") == 0) ledMode = 2;
  else if (strcmp(command, "BEEP") == 0) {
    tone(buzzerPin, 1000, 200);
  } else if (strncmp(command, "LIGHT=", 6) == 0) {
    const char *digits = command + 6;
    if (*digits == '\0') return;
    for (const char *p = digits; *p; ++p) {
      if (*p < '0' || *p > '9') return;
    }
    // Bound the text before conversion to avoid integer overflow.
    if (strlen(digits) > 4) return;
    long value = strtol(digits, NULL, 10);
    if (value >= 0 && value <= 1023) lightThreshold = (int)value;
  }
}

void updateLightAlert(int lightRaw) {
  bool ledOn = ledMode == 1 || (ledMode == 0 && lightRaw < lightThreshold);
  digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
}

// Measure the round-trip echo time. Timeout or out-of-range means unknown (-1).
float readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duration = pulseIn(echoPin, HIGH, 25000UL);
  if (duration == 0) return -1.0;
  float distance = duration * 0.0343f / 2.0f;
  if (distance < 2.0f || distance > 400.0f) return -1.0;
  return distance;
}

// Q/M/E report the Arduino's applied threshold, mode and actual LED state.
void printReadings(float temperature, float humidity, int lightRaw, float distance) {
  Serial.print("T="); Serial.print(temperature, 1);
  Serial.print(";H="); Serial.print(humidity, 1);
  Serial.print(";L="); Serial.print(lightRaw);
  Serial.print(";D="); Serial.print(distance, 1);
  Serial.print(";Q="); Serial.print(lightThreshold);
  Serial.print(";M="); Serial.print(ledMode);
  Serial.print(";E="); Serial.println(digitalRead(LED_BUILTIN));
}
