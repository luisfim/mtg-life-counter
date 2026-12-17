# Power use, brightness, and battery display

## CPU and display updates

The firmware requests a fixed **160 MHz CPU clock once at startup**, before initializing the display and touch peripherals. If the request fails, it keeps the existing frequency and logs that result. On ESP32-S3 this setting keeps the APB clock at 80 MHz. No additional library or Arduino IDE CPU-frequency change is required.

Timers still accumulate elapsed `millis()` differences. Arduino-ESP32 3.3.12 implements `millis()` using `esp_timer_get_time()/1000`, not a loop counter or CPU-cycle count. Rendering and CPU speed do not determine how many seconds are credited. Menus still pause game time; changing players still resets the turn timer.

Static menus redraw on changes. During a game, the clocks request a frame when a displayed second changes. Life adjustments, touch feedback, battery changes, and dice/roulette animations continue to update the screen. Holding a motionless finger does not continuously repaint an unchanged screen. The loop yields for 16 ms on static screens and 4 ms during interactions or animations. These are task delays, not light/deep sleep; the screen stays on and USB remains available.

Wi-Fi, Bluetooth, microphone capture, and audio playback are never initialized. On the original SpotPear profile, startup also holds amplifier GPIO46 low and sends the ES8311 the ESP-ADF standby sequence over its separate I²C bus (SDA15/SCL14, address 0x18). That bus is then released. This is shutdown-only register configuration, not an audio playback driver. The proposed XIAO profile does not access those pins or that codec.

## Brightness

The menu uses a **0–100% user scale** mapped to a physical PWM duty of **15–100%**:

| Menu | Physical backlight duty |
|---:|---:|
| 0% | 15% |
| 25% | 36% |
| 50% | 58% |
| 75% | 79% |
| 100% | 100% |

`brightnessToHardware()` in `Brightness.h` uses `15 + round(menu * 85 / 100)`. PWM duty is not a measurement of perceived brightness or current. Polarity remains board-specific: active-low on SpotPear, active-high on the proposed display wiring.

Optional dimming after 60 seconds reduces the physical duty by 25%, with a floor of 15%. It never deliberately turns the screen off. Older saved brightness values are converted to the new menu scale while preserving the previous physical duty. The new scale is saved as `light-ui`; `light` retains the equivalent physical value for compatibility. The default remains approximately 70% physical duty (65% on the new menu scale).

## Battery percentage

The original SpotPear prototype was observed to top out at about 90% on the previous reference curve. **For profile 0 only**, the displayed estimate is now `round(reference * 100 / 90)`, limited to 0–100%:

| Previous reference | New display |
|---:|---:|
| 0% | 0% |
| 45% | 50% |
| 90% or above | 100% |

The original raw ADC curve and its empty endpoint remain unchanged. ADC 2410 maps to 90% in that curve and now displays 100%. Adjust `SPOTPEAR_FULL_REFERENCE_PERCENT` in `Battery.h` if physical measurements justify a different full-charge reference.

The proposed **XIAO profile keeps its own millivolt-based curve** (4.2 V = 100%, 4.0 V = 90%); the SpotPear rescaling is not applied to it. Both profiles sample every six seconds, average 16 readings, and smooth estimates while allowing convergence to 0 and 100. Invalid samples show `--%`.

This changes the display estimate, not charging behavior or battery capacity. The lower end still needs a real discharge test. Voltage under load and while charging can affect the estimate; this is not a dedicated fuel gauge.

## Check on hardware

1. After upload, look for `CPU: 160 MHz (power saving)` in Serial Monitor at 115200 baud.
2. Compare game time against a separate stopwatch for several minutes. Check menu pauses and turn resets.
3. Test brightness at both ends and allow optional dimming to activate at the minimum setting.
4. Check a fully charged battery, then monitor a normal discharge. Compare runtime using the same brightness and interaction pattern.

Desktop tests and both target builds verify the code paths. Runtime savings in hours or percentages have not been measured. The extracted MTG-only build and proposed XIAO assembly still need physical verification.

## References

- [Arduino-ESP32 3.3.12 timekeeping implementation](https://github.com/espressif/arduino-esp32/blob/3.3.12/cores/esp32/esp32-hal-misc.c)
- [Arduino-ESP32 3.3.12 CPU-frequency implementation](https://github.com/espressif/arduino-esp32/blob/3.3.12/cores/esp32/esp32-hal-cpu.c)
- [ESP Timer on ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/esp_timer.html)
- [Espressif ESP-ADF ES8311 suspend sequence](https://github.com/espressif/esp-adf/blob/release/v2.x/components/audio_hal/driver/es8311/es8311.c)
