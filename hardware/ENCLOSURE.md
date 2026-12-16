# Enclosure

## Off-the-shelf option to adapt

A concrete reference is the **Hammond 1591XXBSBK** black ABS enclosure. Check the current [official mechanical drawing](https://www.hammfg.com/part/1591XXBSBK) and internal dimensions. It is a rectangular prototyping option, not a ready-made round case for this assembly.

Provide openings for the visible display/touch area and USB-C, access to BOOT or an external button, internal board mounting, and battery insulation. Factory standoffs may require adapters; this project does not claim the display mounts directly to them.

## Custom round 3D-printed option

To reproduce the first device's appearance, design an enclosure specifically for **XIAO ESP32-S3 Plus + Waveshare 1.28inch Touch LCD + the selected battery**. Use official mechanical drawings and the received parts as references.

Check the following:

- LCD visible area is approximately 32.4 mm in diameter; glass, touch panel, and PCB are larger. Do not size the enclosure from the 1.28-inch diagonal alone.
- Confirm the actual display PCB/flex outline, mounting, and cable space. Manufacturer pages/revisions show different module dimensions; measure the received unit.
- Reference Adafruit 1578 battery: 29×36×4.75 mm, plus protection, wires, and connector. Allow clearance without compressing the cell or placing screws through it.
- Allow space for the XIAO, USB connector, solder joints, wiring, and BOOT access.
- Use a removable lid and insulation between boards and battery.

**No validated STL is included yet.** A generic model is not presented as a guaranteed fit. The [SpotPear STEP/DWG resources](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html) describe the original product; they are not a confirmed enclosure for the XIAO build.
