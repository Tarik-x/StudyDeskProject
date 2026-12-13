#include <cassert>
#include <cmath>
#include <cstdint>
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>
using byte=uint8_t;using std::isnan;
const int A0=14, LED_BUILTIN=13, OUTPUT=1, INPUT=0, HIGH=1, LOW=0;
int pins[30]={};unsigned long clockNow=0,echoTime=0;int adc=20,tones=0;
void pinMode(int,int){} void digitalWrite(int p,int v){pins[p]=v;} int digitalRead(int p){return pins[p];} int analogRead(int){return adc;}
unsigned long millis(){return clockNow;} void delayMicroseconds(int){} unsigned long pulseIn(int,int,unsigned long){return echoTime;}
void tone(int p,int hz,int duration){assert(p==6&&hz==1000&&duration==200);tones++;}
struct SerialMock {
 std::string input,output;
 void begin(int rate){assert(rate==9600);} int available(){return !input.empty();}
 int read(){char c=input[0];input.erase(0,1);return c;}
 template<class T> void print(T v){std::ostringstream s;s<<v;output+=s.str();}
 void print(byte v){print((int)v);} void print(float v,int digits){std::ostringstream s;s<<std::fixed<<std::setprecision(digits)<<v;output+=s.str();}
 template<class T>void println(T v){print(v);output+='\n';}
} Serial;
// Arduino's sketch preprocessor normally generates these declarations.
void readCommands();void applyCommand(const char*);void updateLightAlert(int);float readDistanceCm();void printReadings(float,float,int,float);
#include "../arduino/Study_Desk_Monitor/Study_Desk_Monitor.ino"
int main(){
 setup();assert(lightThreshold==60&&ledMode==0);
 updateLightAlert(59);assert(pins[13]==1);updateLightAlert(60);assert(pins[13]==0);
 applyCommand("LED=ON");updateLightAlert(1000);assert(pins[13]==1);
 applyCommand("LED=OFF");updateLightAlert(0);assert(pins[13]==0);
 applyCommand("LED=AUTO");applyCommand("LIGHT=0");assert(lightThreshold==0);
 applyCommand("LIGHT=1023");assert(lightThreshold==1023);
 for(auto s:{"LIGHT=1024","LIGHT=-1","LIGHT=60abc","LIGHT=","LIGHT=999999999999999999999","LIGHT=6.0","LIGHT= 60"}){applyCommand(s);assert(lightThreshold==1023);}
 applyCommand("LED=ONjunk");assert(ledMode==0);
 Serial.input=std::string(45,'X')+"LIGHT=4\nLIGHT=60\r\nLED=OFF\n";readCommands();assert(lightThreshold==60&&ledMode==2);
 applyCommand("BEEP");assert(tones==1);
 echoTime=0;assert(readDistanceCm()==-1);echoTime=10;assert(readDistanceCm()==-1);echoTime=24000;assert(readDistanceCm()==-1);
 echoTime=2000;assert(std::abs(readDistanceCm()-34.3)<.01);
 Serial.output="";applyCommand("LED=AUTO");clockNow=2000;loop();
 assert(Serial.output=="T=25.0;H=40.0;L=20;D=34.3;Q=60;M=0;E=1\n");
 auto n=Serial.output.size();clockNow=2001;Serial.input="LED=OFF\n";loop();assert(pins[13]==0&&Serial.output.size()==n);
 std::cout<<"PASS: host C++ syntax and simulated command, timeout, LED, serial framing and scheduling checks. Not an AVR build.\n";
}
