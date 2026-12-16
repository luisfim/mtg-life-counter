#pragma once
// 0 = existing SpotPear BOX (default); 1 = proposed XIAO ESP32-S3 Plus build.
// Override with -DMTG_BOARD=1 or edit this default for Arduino IDE.
#ifndef MTG_BOARD
#define MTG_BOARD 0
#endif
#if MTG_BOARD == 0
constexpr int LCD_SCK=4,LCD_MOSI=2,LCD_CS=5,LCD_DC=47,LCD_RST=38,SCREEN_BL=42;
constexpr int TOUCH_SDA=11,TOUCH_SCL=7,TOUCH_INT=12,TOUCH_RST=6;
constexpr int USER_BUTTON=0,BATTERY_ADC=1;
constexpr bool BACKLIGHT_ACTIVE_LOW=true,SPOTPEAR_POWER_LATCH=true;
constexpr uint8_t SCREEN_MADCTL=0x40;
#elif MTG_BOARD == 1
// XIAO labels: D8=SCK, D10=MOSI, D1=CS, D2=DC, D3=RST, D0=BL.
// D4/D5=touch I2C; D6/D7=touch IRQ/reset. BOOT is the onboard GPIO0 key.
constexpr int LCD_SCK=7,LCD_MOSI=9,LCD_CS=2,LCD_DC=3,LCD_RST=4,SCREEN_BL=1;
constexpr int TOUCH_SDA=5,TOUCH_SCL=6,TOUCH_INT=43,TOUCH_RST=44;
constexpr int USER_BUTTON=0,BATTERY_ADC=10;
constexpr bool BACKLIGHT_ACTIVE_LOW=false,SPOTPEAR_POWER_LATCH=false;
constexpr uint8_t SCREEN_MADCTL=0x40;
#else
#error Unsupported MTG_BOARD: choose 0 or 1
#endif
// Validate optical alignment and colors on the actual DIY display.
constexpr bool TOUCH_FLIP_X=false,TOUCH_FLIP_Y=false,TOUCH_SWAP=false;
constexpr bool DISPLAY_INVERT=true;
// DIY battery sensing: add external 100k + 100k divider; never connect BAT+ directly to an ADC.
constexpr float DIY_BATTERY_DIVIDER=2.0f;
