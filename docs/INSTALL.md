# Installation

## Arduino IDE 2

Open `firmware/MTGLifeCounter/MTGLifeCounter.ino` and keep all files in the sketch folder together.

Install `esp32 by Espressif Systems` **3.3.12** in **Boards Manager**. If needed, add this URL under **File → Preferences → Additional boards manager URLs**:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Install these libraries in **Library Manager**:

| Library | Reference version |
|---|---|
| Adafruit GFX Library | 1.11.11 |
| Adafruit GC9A01A | 1.1.1 |
| Adafruit BusIO | 1.17.0 |

`BoardConfig.h` defaults to `MTG_BOARD 0` for SpotPear. Change it to `1` only for the XIAO assembly described in the [wiring guide](../hardware/WIRING.md).

| Tools option | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| USB Mode | Hardware CDC and JTAG |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Upload Speed | 115200 |
| Erase All Flash Before Sketch Upload | Disabled |
| Partition Scheme | Keep the previous table; the default 1.2 MB application partition is sufficient |

Select **Tools → Port**, then click **Upload**. The firmware configures GPIOs explicitly, so the generic board selection is used to compile both profiles. This does not replace selecting the correct profile in the code.

## Arduino CLI

```bash
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install 'Adafruit GFX Library@1.11.11' 'Adafruit GC9A01A@1.1.1' 'Adafruit BusIO@1.17.0'

# Original SpotPear
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi,UploadSpeed=115200 firmware/MTGLifeCounter

# XIAO Plus with the proposed wiring
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi,UploadSpeed=115200 --build-property 'compiler.cpp.extra_flags=-DMTG_BOARD=1' firmware/MTGLifeCounter
```

Use the same FQBN when uploading and select the port reported by `arduino-cli board list`. No audio files, SD card, or API credentials are required.

## Ubuntu serial-port troubleshooting

- **Permission denied:** run `sudo usermod -aG dialout "$USER"`, then sign out and back in.
- **No such file or directory:** reconnect the device and check **Tools → Port**; `/dev/ttyACM0` may change.
- **Port busy:** close other serial monitors or programs using that port.
- Bootloader entry failure: follow the board manufacturer's BOOT/RESET procedure.

## Preserve a saved game

The firmware retains `magic-v2` / `match-v4`. Avoid erasing flash or changing the partition layout unnecessarily. V2/V3 imports remain available. Older colors are normalized to six choices; continuing a game does not randomize colors.

## First hardware check

Check display orientation, colors, touch, battery readings, and BOOT behavior. On XIAO, also verify backlight polarity. Compilation cannot detect swapped wires or panel-revision differences.

## Power-saving update

No new libraries are needed. The firmware sets the CPU to 160 MHz before peripheral initialization; check `CPU: 160 MHz (power saving)` in Serial Monitor at 115200 baud. The menu still opens directly into Magic. Match saves and record formats remain unchanged; keep **Erase All Flash Before Sketch Upload: Disabled**.

Brightness now displays 0–100%, corresponding to a physical 15–100% PWM range. Old settings are converted on load. On SpotPear only, the previous battery reference of 90% now displays 100%; the XIAO millivolt curve is unchanged. See [power and battery checks](POWER.md).
