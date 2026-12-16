#pragma once
#include "Arduino.h"
class TwoWire {public:TwoWire(int=0){} bool begin(int,int,uint32_t=100000){return true;}void end(){}void setTimeOut(int){}void beginTransmission(int){}size_t write(uint8_t){return 1;}uint8_t endTransmission(bool=true){return 0;}template<class T> size_t requestFrom(T,uint8_t n,bool=true){return n;}int read(){return 0;}int available(){return 1;}};
inline TwoWire Wire;
