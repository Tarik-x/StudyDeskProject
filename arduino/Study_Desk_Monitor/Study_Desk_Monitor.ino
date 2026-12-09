#include <DHT.h>

const int lightPin = A0;
const int dhtPin = 2;
const int lightThreshold = 60;

DHT dht(dhtPin, DHT11);

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  dht.begin();
}

void loop() {
  int lightRaw = analogRead(lightPin);
  updateLightAlert(lightRaw);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT11 sensor!");
  } else {
    printReadings(temperature, humidity, lightRaw);
  }

  delay(2000);
}

// Turn on the LED when the light reading is below the threshold.
void updateLightAlert(int lightRaw) {
  if (lightRaw < lightThreshold) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }
}

// Send all readings on one line.
void printReadings(float temperature, float humidity, int lightRaw) {
  Serial.print("T=");
  Serial.print(temperature, 1);
  Serial.print(";H=");
  Serial.print(humidity, 1);
  Serial.print(";L=");
  Serial.println(lightRaw);
}