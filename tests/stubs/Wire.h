#pragma once
#include "Arduino.h"
inline uint8_t touchPacket[6]={},codecRegisters[256]={};
inline bool codecBusStarted=false;
class TwoWire {
 int bus,addr=0,readIndex=0;std::vector<uint8_t> sent;
 public:
 TwoWire(int n=0):bus(n){} bool begin(int,int,uint32_t=100000){if(bus==1)codecBusStarted=true;return true;}void end(){}void setTimeOut(int){}
 void beginTransmission(int a){addr=a;sent.clear();}
 size_t write(uint8_t value){sent.push_back(value);return 1;}
 uint8_t endTransmission(bool=true){if(bus==1&&addr==0x18&&sent.size()==2)codecRegisters[sent[0]]=sent[1];return 0;}
 template<class T> size_t requestFrom(T a,uint8_t n,bool=true){addr=a;readIndex=0;return n;}
 int read(){return bus==0&&addr==0x15?touchPacket[readIndex++%6]:0;}int available(){return 1;}
};
inline TwoWire Wire;
