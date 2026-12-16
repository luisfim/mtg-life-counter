# MTG Life Counter

A standalone **Magic: The Gathering** life counter for ESP32-S3, featuring a round 1.28-inch touchscreen and a pixel-art interface. Supports **1–4 players**, with no phone, account, internet connection, or AI service required.

![MTG Life Counter screens](docs/images/preview.png)

## Demo video

**Coming soon.** This space is reserved for the demonstration video.

<!-- VIDEO_DEMO: replace this comment with [▶ Watch the demo](YOUR_VIDEO_URL). -->

## Features

- Configurable starting life: defaults to 20 for 1–2 players and 40 for 3–4.
- Negative life totals and accelerated adjustments while holding −/+.
- Commander damage tracked separately by source player and commander A/B. Damage also reduces life; 21 damage from a single commander is highlighted.
- One poison total per player, highlighted at 10 counters.
- Starting-seat roulette: the selected seat becomes P1, followed by P2/P3/P4 clockwise.
- Game, turn, and player timers. The round increases only after every player has taken a turn. Menus pause the timers.
- Blue, green, black, white, red, and gray/colorless player colors. Colors are randomized **only when starting a new game**; tap a player's name to change their color later.
- Animated coin, d6, d20, and planar die rolls; selecting a die starts the roll.
- A generic counter and a power/toughness (+1/+1) counter, both supporting negative values.
- Saved-game persistence with a Continue option.
- Estimated battery percentage on every screen and optional gentle dimming after 60 seconds.

This repository contains **only the MTG life counter and its supporting tools**. It includes no other games, sound effects, microphone support, or AI assistant features. Documentation and on-device UI are in English.

## Hardware: four main parts

The original prototype uses a complete **SpotPear ESP32-S3 Touch LCD 1.28 BOX N16R8**. Its audio and AI-oriented hardware are not used by this firmware. A dedicated device can instead be assembled from separate components:

| Part | Suggested dedicated-build component | Status |
|---|---|---|
| Microcontroller | **Seeed Studio XIAO ESP32-S3 Plus**, 16 MB flash / 8 MB PSRAM, with USB-C battery charging | Firmware profile included; physical assembly not yet validated |
| Display | **Waveshare 1.28inch Touch LCD**, 240×240, GC9A01 + CST816S, SPI + I²C | Choose the touch model, not the non-touch LCD module |
| Battery | **Adafruit 1578**, protected 3.7 V / 500 mAh LiPo, 29×36×4.75 mm, or a compatible reputable alternative | Dedicated-build suggestion, not an identification of the original SpotPear battery |
| Enclosure | **Hammond 1591XXBSBK**, a black ABS project box to adapt, or a custom round 3D-printed enclosure | Requires display/USB openings and internal mounting; not a drop-in SpotPear replacement |

Wires, mounting hardware, and two 100 kΩ resistors for XIAO battery sensing are also needed. An external Back button and a physical battery power switch are optional; the board's BOOT button can serve as Back.

See the [parts list, links, and alternatives](hardware/BOM.md), [wiring tables](hardware/WIRING.md), and [enclosure guidance](hardware/ENCLOSURE.md).

The dedicated build is a documented proposal with verified compilation. Display, touch, orientation, battery readings, and enclosure fit still need physical testing. The firmware was extracted from the counter developed for the SpotPear; this standalone sound-free edition also needs an upload and hardware check.

## Install with Arduino IDE 2

1. Download the repository using **Code → Download ZIP**, then extract it.
2. Open `firmware/MTGLifeCounter/MTGLifeCounter.ino`. Keep all files in that sketch folder together.
3. In **Boards Manager**, install `esp32 by Espressif Systems` **3.3.12**.
4. In **Library Manager**, install `Adafruit GFX Library` **1.11.11**, `Adafruit GC9A01A` **1.1.1**, and `Adafruit BusIO` **1.17.0**.
5. Select the profile in `BoardConfig.h`: `MTG_BOARD 0` for the original SpotPear, or `MTG_BOARD 1` for the documented XIAO build. The default is **0**.
6. Under **Tools**, select **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled**, **USB Mode: Hardware CDC and JTAG**, **Flash Size: 16MB (128Mb)**, **PSRAM: OPI PSRAM**, and **Upload Speed: 115200**. The firmware sets GPIOs explicitly for both profiles; these are the reference compilation settings.
7. Keep the previous **Partition Scheme** and set **Erase All Flash Before Sketch Upload: Disabled** to preserve saves. The reference build uses the default 1.2 MB application partition, which is sufficient.
8. Select **Tools → Port** and click **Upload**. Upload automatically compiles the sketch.

See the [full installation guide, CLI commands, and Ubuntu troubleshooting](docs/INSTALL.md).

## Controls

The device boots directly into **MTG LIFE COUNTER**: Continue, New Game, Counter, Dice, and Settings.

- **1–2 players:** the broad −/+ side regions adjust life; tap near the life total to open player details.
- **3–4 players:** tap a life total to open details and make adjustments.
- **Player details:** tap the name to change color. Commander damage and poison controls are below the life total.
- **Center timer:** tap to advance the turn; hold to view statistics.
- **Back:** briefly press BOOT. Holding it for at least 0.75 seconds uses the screen's contextual confirmation, or goes back on other screens.
- **+1/+1 counter:** top increases both values, bottom decreases both, left increases power only, and right increases toughness only.
- **Generic counter:** top increases and bottom decreases. Going back resets temporary counters.

On the **SpotPear**, the right button remains a physical power control. It is not a Next button, and there is no two-button power gesture. The XIAO does not gain that power button through software; an optional physical switch must be included in the assembly.

## Development and tests

```bash
bash tests/run.sh
```

Tests cover life, commander damage, poison, rounds, save migration, orientation, navigation, counters, dice, and battery conversion. CI runs native tests and compiles both hardware profiles.

The `match-v4` save format and `magic-v2` namespace are preserved, including V2/V3 migration. Life/damage changes are saved when an adjustment ends and when entering menus; active-game timers are saved every 30 seconds. A sudden power cut can lose that last interval of timer progress.

See [architecture](docs/ARCHITECTURE.md) and [validation](docs/VALIDATION.md). Battery percentage is a voltage-based estimate, not a dedicated fuel-gauge reading; real battery runtime has not been measured.

## License

[GPL-3.0](LICENSE). Third-party libraries retain their own licenses and are installed separately. This is an independent fan project, not affiliated with Wizards of the Coast, SpotPear, Seeed Studio, or Waveshare.
