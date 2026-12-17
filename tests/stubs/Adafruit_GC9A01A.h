#pragma once
#include "Adafruit_GFX.h"
#include "SPI.h"
inline unsigned presentedFrames=0;
class Adafruit_GC9A01A{public:Adafruit_GC9A01A(SPIClass*,int,int,int){}void begin(int){}void setRotation(int){}void sendCommand(int,const uint8_t*,int){}void invertDisplay(bool){}void drawRGBBitmap(int,int,uint16_t*,int,int){presentedFrames++;}};
