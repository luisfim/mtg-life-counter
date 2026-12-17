# Changelog

## 1.1.0 — Power and display calibration

- Set CPU frequency to 160 MHz before peripheral initialization.
- Redraw on changes and displayed-second transitions; yield longer on static screens without sleeping the device.
- Keep elapsed-time clocks, menu pauses, turn behavior, and match-save compatibility.
- Map menu brightness 0–100 to physical duty 15–100, preserve a 15% dimming floor, and migrate older settings.
- Rescale the original SpotPear battery reference from 90% to displayed 100%; keep the XIAO voltage curve unchanged.
- Make smoothed battery estimates converge at both ends of the scale.
- Shut down the original SpotPear amplifier/codec at boot, without adding playback or recording.
- Add power regressions for both profiles and document remaining hardware/runtime checks.

## 1.0.1 — English edition

- Translate all documentation, on-device labels, and preview captions to English.
- Keep the same game rules, pin assignments, and save compatibility.

## 1.0.0 — MTG edition

- Extract the MTG counter from the V5 multi-application firmware.
- Remove Genius, Magic 8 Ball, all audio samples, and audio drivers.
- Boot directly into the MTG menu, with Dice and Settings shortcuts.
- Keep life, commander damage, poison, turns, persistence, and counters.
- Randomize colors only when starting a new game.
- Centralize pin assignments in BoardConfig.h and add a proposed XIAO ESP32-S3 Plus profile.
- Document specific parts, enclosure options, wiring, and a demo-video placeholder.
