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
#include "Brightness.h"
#if defined(ARDUINO_ARCH_ESP32)
#include <esp32-hal-cpu.h>
#endif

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
  percent=constrain(percent,15,100);
  // Keep at least 15% physical duty. Polarity depends on the board profile.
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
void disableUnusedBoardAudio(){
#if MTG_BOARD == 0
  // SpotPear only: this edition never plays or records audio. Disable PA,
  // then suspend the ES8311 using Espressif's ESP-ADF standby sequence.
  // This bus is separate from the touchscreen's Wire bus.
  pinMode(46,OUTPUT);digitalWrite(46,LOW);
  TwoWire unusedCodecBus(1);
  if(!unusedCodecBus.begin(15,14,100000))return;
  unusedCodecBus.setTimeOut(25);
  unusedCodecBus.beginTransmission(0x18);
  if(unusedCodecBus.endTransmission()==0){
    const uint8_t registers[][2]={{0x32,0x00},{0x17,0x00},{0x0E,0xFF},{0x12,0x02},
      {0x14,0x00},{0x0D,0xFA},{0x15,0x00},{0x45,0x01}};
    bool ok=true;
    for(const auto &reg:registers){
      unusedCodecBus.beginTransmission(0x18);unusedCodecBus.write(reg[0]);unusedCodecBus.write(reg[1]);
      ok=(unusedCodecBus.endTransmission()==0)&&ok;
    }
    if(!ok)Serial.println("Unused codec standby failed");
  }
  unusedCodecBus.end();
#endif
}
void hardwareBegin(){
  // Power latch used by the SpotPear manufacturer's board implementation.
  if(SPOTPEAR_POWER_LATCH){rtc_gpio_hold_dis(GPIO_NUM_3);rtc_gpio_init(GPIO_NUM_3);
    rtc_gpio_set_direction(GPIO_NUM_3,RTC_GPIO_MODE_OUTPUT_ONLY);rtc_gpio_set_level(GPIO_NUM_3,1);}
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_ESP32)
  // Apply once before peripherals. millis() uses esp_timer, not CPU cycles.
  bool reduced=setCpuFrequencyMhz(160);
  Serial.printf("CPU: %u MHz (%s)\n",getCpuFrequencyMhz(),reduced?"power saving":"unchanged; frequency request failed");
#endif
  // Wi-Fi/Bluetooth and microphone/I2S RX are never initialized.
  disableUnusedBoardAudio();
  pinMode(USER_BUTTON,INPUT_PULLUP);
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
