# Architecture

- `firmware/MTGLifeCounter/MTGLifeCounter.ino`: Arduino entry point.
- `MagicApp.h`: navigation, screens, gestures, timers, and persistence.
- `MagicCore.h`: game rules and saved-match format, independent of Arduino.
- `Migration.h`, `LegacyV2.h`, `LegacyV3.h`: migration from earlier saves.
- `BoardConfig.h`: pin assignments and SpotPear/XIAO profile differences.
- `Hardware.h`: LCD, framebuffer, touch, and backlight control.
- `Battery.h`: ADC sampling and approximate percentage conversion.
- `tests/`: desktop rules/integration tests with hardware API substitutes.
- `hardware/`: components, wiring, power, and enclosure options.

The interface uses Adafruit GFX and a 240×240 RGB565 framebuffer with the built-in bitmap font. No remote fonts are used. The palette follows the prototype's GC9A01 color profile; panel revision and MADCTL may require physical alignment on the dedicated build.

Timers advance only in `View::Main`. Dice use a nonblocking 560 ms animation. Temporary counters are not persisted. Games use NVS and an FNV checksum to detect accidental data changes; the checksum is not a cryptographic security mechanism.

This edition contains no networking, accounts, credentials, data collection, audio, third-party entertainment clips, or AI features.
