# Wiring

## Profile 0: original SpotPear

The default in `BoardConfig.h`. No rewiring of the assembled board is required.

| Signal | ESP32-S3 GPIO |
|---|---:|
| LCD SCK / MOSI / CS | 4 / 2 / 5 |
| LCD DC / RESET / backlight | 47 / 38 / 42 |
| Touch SDA / SCL | 11 / 7 |
| Touch IRQ / RESET | 12 / 6 |
| Back / BOOT | 0 |
| Battery ADC | 1 |
| Power latch | 3 |

Backlight is active LOW. GPIO3 maintains power as in the board reference firmware. The physical power button is controlled by the SAM8108 circuit.

## Profile 1: XIAO ESP32-S3 Plus + Waveshare 1.28inch Touch LCD

**Compilation verified; physical assembly not yet tested.** GPIO numbers are ESP32 pins, not XIAO D labels. Change the `MTG_BOARD` default to `1`, or compile with `-DMTG_BOARD=1`.

| Display pin / function | XIAO pin | GPIO |
|---|---|---:|
| VCC | 3V3 | — |
| GND | GND | — |
| LCD CLK / SCK | D8 | 7 |
| LCD DIN / MOSI | D10 | 9 |
| LCD CS | D1 | 2 |
| LCD DC | D2 | 3 |
| LCD RST | D3 | 4 |
| LCD BL | D0 | 1 |
| TP SDA | D4 | 5 |
| TP SCL | D5 | 6 |
| TP INT | D6 | 43 |
| TP RST | D7 | 44 |
| Back button | BOOT, or an external button between GPIO0 and GND | 0 |
| Battery divider midpoint | D16 / ADC_BAT | 10 |

### Battery divider

| Connection | Destination |
|---|---|
| BAT+ | One end of 100 kΩ resistor R1 |
| Other end of R1 | GPIO10 measurement point and one end of R2 |
| Other end of 100 kΩ resistor R2 | GND / BAT− |

At a 4.2 V cell voltage, the measurement point is approximately 2.1 V. `DIY_BATTERY_DIVIDER=2.0` matches this circuit. The ADC uses `analogReadMilliVolts`; the percentage curve is approximate and can be calibrated in `Battery.h`.

### Assembly sequence

1. Verify the revision and pinout of the boards received. Disconnect the battery while wiring.
2. Connect display/touch using the table and labeled signals; do not assume wire colors define a pin order.
3. Test over USB first with `MTG_BOARD=1`.
4. Check touch, red/blue/green, orientation, and backlight. `SCREEN_MADCTL`, `DISPLAY_INVERT`, `TOUCH_FLIP_X/Y`, `TOUCH_SWAP`, and BL polarity are configurable in `BoardConfig.h`.
5. Add the divider and check readings, then connect a compatible protected battery to the manufacturer-designated pads. Check polarity before applying power.
6. Finalize enclosure openings and mounting only after bench testing.

The program does not start Wi-Fi, Bluetooth, or audio. The original SpotPear profile also disables its integrated amplifier and places its codec in standby; those shutdown-only accesses do not run on the XIAO profile. Power behavior and electrical limits depend on the chosen boards. BOOT is not a battery-disconnect circuit; a physical power switch is a separate component.
