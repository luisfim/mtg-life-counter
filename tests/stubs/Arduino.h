#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
using std::min;using std::max;
template<class T,class U,class V> T constrain(T v,U a,V b){return v<a?T(a):v>b?T(b):v;}
class String:public std::string{public:using std::string::string;String(char c):std::string(1,c){} String(char*s):std::string(s){} String(const std::string&s):std::string(s){} template<class T> String(T n):std::string(std::to_string(n)){} String substring(size_t a,size_t b)const{return substr(a,b-a);} };
inline uint32_t fakeMillis=0;inline uint32_t millis(){return fakeMillis;}inline void delay(uint32_t n){fakeMillis+=n;}
struct SerialClass{void begin(int){} template<class... T> void printf(const char*,T...){} void println(const char*){} };inline SerialClass Serial;
#define IRAM_ATTR
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define FALLING 1
#define BIT(n) (1u<<(n))
#define log_e(...) ((void)0)
#define portTICK_PERIOD_MS 1
#define pdMS_TO_TICKS(n) (n)
#define portMAX_DELAY 0xffffffffu
#define pdTRUE 1
#define pdPASS 1
inline bool pinWritten[49]={};inline int pinLevels[49]={};
inline void pinMode(int,int){}inline void digitalWrite(int pin,int value){pinWritten[pin]=true;pinLevels[pin]=value;}inline int digitalRead(int){return HIGH;}
inline int digitalPinToInterrupt(int n){return n;}inline void attachInterrupt(int,void(*)(),int){}
inline bool ledcAttach(int,int,int){return true;}inline void ledcWrite(int,int){}
#define ADC_11db 3
inline int fakeADC=2250;
inline int analogRead(int){return fakeADC;}
inline void analogReadResolution(int){}
inline void analogSetPinAttenuation(int,int){}
#define PROGMEM
using boolean=bool;
class __FlashStringHelper;
using std::swap;
inline int fakeMillivolts=1900;inline int analogReadMilliVolts(int){return fakeMillivolts;}
