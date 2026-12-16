#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <driver/rtc_io.h>
#include <esp_system.h>
#include <math.h>
#include "BoardConfig.h"

Adafruit_GC9A01A lcd(&SPI,LCD_DC,LCD_CS,LCD_RST);
GFXcanvas16 fb(240,240);
constexpr uint16_t INK=0x0000, PAPER=0xffff, MUTED=0x7bef;
bool pwmOK=false;
volatile bool touchIRQ=false;
void IRAM_ATTR touchInterrupt(){touchIRQ=true;}
uint16_t shade(uint16_t c,int p){return (((c>>11)*p/100)<<11)|((((c>>5)&63)*p/100)<<5)|((c&31)*p/100);}
void label(int x,int y,const String &s,int size=2,uint16_t color=PAPER){
  fb.setTextWrap(false);fb.setTextColor(color);fb.setTextSize(size);
  int16_t bx,by;uint16_t w,h;fb.getTextBounds(s,0,0,&bx,&by,&w,&h);
  fb.setCursor(x-w/2-bx,y-h/2-by);fb.print(s);
}
void present(){lcd.drawRGBBitmap(0,0,fb.getBuffer(),240,240);}
void backlight(int percent){
  percent=constrain(percent,1,100);
  // Active-low PWM: 0 = full light, 255 = off. Never intentionally turn off.
  if(pwmOK)ledcWrite(SCREEN_BL,BACKLIGHT_ACTIVE_LOW?255-(percent*255/100):(percent*255/100));
}
uint32_t rng(uint32_t n){if(!n)return 0;uint32_t r,cut=(uint32_t)(-n)%n;do{r=esp_random();}while(r<cut);return r%n;}
bool touchRead(int &x,int &y,bool &down){
  Wire.beginTransmission(0x15);Wire.write(1);
  if(Wire.endTransmission(false))return false;
  if(Wire.requestFrom((uint8_t)0x15,(uint8_t)6)!=6)return false;
  uint8_t b[6];for(int i=0;i<6;i++)b[i]=Wire.read();
  down=(b[1]&15)>0;x=((b[2]&15)<<8)|b[3];y=((b[4]&15)<<8)|b[5];
  if(TOUCH_SWAP){int t=x;x=y;y=t;}if(TOUCH_FLIP_X)x=239-x;if(TOUCH_FLIP_Y)y=239-y;
  return !down||(x>=0&&x<240&&y>=0&&y<240);
}
void hardwareBegin(){
  // Power latch used by the SpotPear manufacturer's board implementation.
  if(SPOTPEAR_POWER_LATCH){rtc_gpio_hold_dis(GPIO_NUM_3);rtc_gpio_init(GPIO_NUM_3);
    rtc_gpio_set_direction(GPIO_NUM_3,RTC_GPIO_MODE_OUTPUT_ONLY);rtc_gpio_set_level(GPIO_NUM_3,1);}
  Serial.begin(115200);pinMode(USER_BUTTON,INPUT_PULLUP);
  pinMode(SCREEN_BL,OUTPUT);digitalWrite(SCREEN_BL,BACKLIGHT_ACTIVE_LOW?HIGH:LOW);
  SPI.begin(LCD_SCK,-1,LCD_MOSI,LCD_CS);lcd.begin(20000000);lcd.setRotation(0);
  lcd.sendCommand(0x36,&SCREEN_MADCTL,1);lcd.invertDisplay(DISPLAY_INVERT);
  if(!fb.getBuffer()){Serial.println("Framebuffer allocation failed");while(true)delay(100);}
  fb.fillScreen(INK);present();
  pwmOK=ledcAttach(SCREEN_BL,5000,8);if(!pwmOK)digitalWrite(SCREEN_BL,BACKLIGHT_ACTIVE_LOW?LOW:HIGH);
  backlight(70);
  Wire.begin(TOUCH_SDA,TOUCH_SCL,100000);Wire.setTimeOut(20);
  pinMode(TOUCH_RST,OUTPUT);digitalWrite(TOUCH_RST,LOW);delay(10);digitalWrite(TOUCH_RST,HIGH);delay(100);
  pinMode(TOUCH_INT,INPUT_PULLUP);attachInterrupt(digitalPinToInterrupt(TOUCH_INT),touchInterrupt,FALLING);
  Wire.beginTransmission(0x15);Wire.write(0xfe);Wire.write(0xff);Wire.endTransmission();
  touchIRQ=true;
}
