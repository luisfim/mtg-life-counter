# Bill of materials and alternatives

## Proposed dedicated build

These are specific suggested components, not parts removed from the original device. Compatibility with the SpotPear enclosure is not implied.

| Qty. | Exact component / specification | Reference | Notes |
|---|---|---|---|
| 1 | Seeed Studio **XIAO ESP32-S3 Plus** | [Official documentation](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) | Plus has 16 MB flash and 8 MB PSRAM, with built-in LiPo charging. The Sense model is different. |
| 1 | Waveshare **1.28inch Touch LCD** | [Official product](https://www.waveshare.com/product/1.28inch-touch-lcd.htm) | 240×240; GC9A01; CST816S. A product named only “LCD Module” may lack touch. |
| 1 | Adafruit **1578**, protected 3.7 V / 500 mAh LiPo | [Product and dimensions](https://www.adafruit.com/product/1578) | 29×36×4.75 mm; 2-pin JST-PH connector. XIAO uses battery pads, so provide suitable wiring/connector and verify polarity. |
| 1 | Hammond **1591XXBSBK**, black ABS enclosure | [Product and mechanical drawing](https://www.hammfg.com/part/1591XXBSBK) | A rectangular prototyping option. Cutouts and mounting are required; consult the current drawing before purchase. |
| 2 | **100 kΩ** resistor, 1%, ≥1/8 W | Common electronic component | External 1:2 battery divider for GPIO10. Never connect BAT+ directly to an ADC. |
| As needed | Flexible wire, insulation, and mounting hardware | — | A data-capable USB-C cable is needed for programming. The proposed display connection uses 3V3. |
| Optional | Normally-open momentary button | — | Between GPIO0 and GND, in parallel with BOOT, for easier enclosure access. |
| Optional | Battery SPST switch | — | Between battery and board power. USB may keep the device powered when the battery switch is off. Account for charging access. |

No speaker, microphone, ES8311 codec, amplifier, or AI board is required. No total price is quoted because supplier pricing, delivery, and taxes vary.

## Alternatives

- **Battery:** a reputable protected single-cell LiPo, 3.7 V nominal / 4.2 V maximum, with suitable charging limits and dimensions. Larger capacity may require a larger enclosure. Runtime in hours has not been validated.
- **Enclosure:** a custom 3D-printed design for the selected components. A round case can reproduce the first prototype's appearance, but needs its own mechanical design and fit checks. See [ENCLOSURE.md](ENCLOSURE.md).
- **ESP32-S3 DevKit N16R8:** a possible bench alternative, but it may not include battery charging. Adapt `BoardConfig.h` and power circuitry rather than copying the XIAO wiring unchanged.
- **Other display:** verify GC9A01/CST816 compatibility, resolution, supply voltage, pinout, and backlight polarity. Matching controllers do not guarantee matching flex cables or enclosure fit.

## Existing reference device

**SpotPear ESP32-S3-Touch-LCD-1.28-BOX-THIN-Bat-Touch / N16R8**, also advertised as “DeepSeek AI Voice Chat Robot BOX ... For XiaoZhi”. This firmware does not depend on its AI features.

The manufacturer's schematic identifies ESP32-S3R8, W25Q128 flash, a 1.28inch Touch LCD, ES8311 codec, NS4150B amplifier, PL4054 charger, and SAM8108 power control. These circuits are integrated into the board. The capacity, commercial model, and dimensions of the author's installed battery have not been confirmed; Adafruit 1578 is not presented as a drop-in replacement.

- [SpotPear product](https://spotpear.com/shop/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html)
- [Manufacturer guide and resources](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html)
- [Schematic](https://cdn-static.spotpear.com/uploads/picture/learn/ESP32/ESP32-S3-LCD-1.28-BOX-THIN/ESP32S3-1.28inch-BOX.pdf)
- [Board reference firmware](https://github.com/78/xiaozhi-esp32/tree/main/main/boards/spotpear/sp-esp32-s3-1.28-box)

## XIAO battery sensing

The XIAO Plus pinout labels D16/GPIO10 as ADC_BAT. That label does not replace the external divider specified here. Do not copy divider ratios from display carrier boards that happen to use a XIAO module; their schematics describe different circuitry.

Connect the battery only to the manufacturer's BAT+/BAT− pads, never to 3V3. Verify actual connector polarity even if it physically fits. The proposed display uses 3V3: the XIAO's 5V pin does not supply 5V when running from the battery alone, as stated in the official guide.
