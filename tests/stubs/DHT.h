#pragma once
#define DHT11 11
class DHT { public: DHT(int,int){} void begin(){} float readTemperature(){return 25.0f;} float readHumidity(){return 40.0f;} };
