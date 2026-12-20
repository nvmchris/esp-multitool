# esp-multitool

DIY ESP32-S3 handheld multitool in the style of the Flipper Zero: Sub-GHz (CC1101), NFC (PN532), IR, WiFi/BLE scanning and BadUSB. It has EU 868 MHz duty-cycle enforcement built in and reads and writes Flipper `.sub` / `.ir` files.

## Hardware target

Prototype on the LilyGO T-Embed CC1101 or an ESP32-S3 devkit (N16R8) wired to a CC1101 868 MHz module, PN532 (I2C), IR receiver/LED, SD card and a display.

## Build, flash, test

```sh
pio run -e esp32s3             # build firmware
pio run -e esp32s3 -t upload   # flash
pio test -e native             # host unit tests
```

Format check: `clang-format --dry-run --Werror src/*.cpp lib/*/*.{h,cpp} test/*/*.cpp`

Owner: nvmchris
