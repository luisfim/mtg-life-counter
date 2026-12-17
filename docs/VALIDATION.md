# Standalone MTG edition validation

## Reference compilation — 1.1.0 power update

Arduino ESP32 core 3.3.12, Adafruit GFX 1.11.11, GC9A01A 1.1.1, and BusIO 1.17.0. Logical board: ESP32S3 Dev Module, 16 MB flash, OPI PSRAM, CDC enabled, and the default 1.2 MB application partition.

| Profile | Program size | Static globals | Local result |
|---|---:|---:|---|
| 0 — Original SpotPear | 397,215 bytes (30%) | 26,436 bytes (8%) | Compilation and linking passed |
| 1 — Proposed XIAO Plus | 396,827 bytes (30%) | 26,436 bytes (8%) | Compilation and linking passed |

The framebuffer is allocated dynamically; static-global totals are not the total runtime RAM footprint.

## Desktop tests

`bash tests/run.sh` passes for both profiles. Coverage includes complete rounds, clockwise order and orientation, negative life, per-source/per-partner commander damage and life reduction, accumulated poison, V2/V3 migration and save checksum, MTG-only navigation, colors preserved over 56 turns, paused menu timers, temporary counters and reset-on-back, dice animation, settings, battery conversion boundaries, safe 0–100 brightness mapping and legacy preference migration/persistence, event-driven repainting, stationary touch, clock intervals exceeding one hour, timer pause/resume, turn resets, and `millis()` wraparound. Tests verify SpotPear-only amplifier/codec shutdown and battery rescaling; the proposed XIAO profile does not access the SpotPear codec and retains its millivolt curve. Battery smoothing is checked for convergence to 0 and 100 and invalid samples.

README images are software renders of the same C++ interface, with illustrative values. They are not photographs of a dedicated hardware assembly.

## Physical verification still needed

The original counter was developed and used on a SpotPear. This extracted edition without sounds or other games has been compiled and logically tested, but still needs an upload and hardware check. The XIAO build is a proposal and must be assembled and bench-tested before being described as validated hardware.

Outstanding checks: color/orientation alignment with the actual LCD revision, touch and backlight, battery measurement/calibration, charging and power consumption, button access, and enclosure fit. No runtime-in-hours guarantee or validated STL is provided.

## Power-update limits

Both real ESP32-S3 builds above include the 160 MHz startup request. Desktop tests use simulated time and peripheral APIs; they verify application time accounting and redraw decisions, not oscillator accuracy or electrical current. The SpotPear full-charge display adjustment comes from the author's observation on the multi-application prototype and is not a capacity calibration. Physical verification of this standalone revision and runtime measurements remain pending. See [power checks](POWER.md).
