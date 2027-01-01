$$\color{red}\text{This program is still in beta stage.}$$
$$\color{red}\text{Due to some problems in the firmware, there is an auto restart problem.}$$

$$\color{red}\text{Chương trình này vẫn đang ở giai đoạn beta.}$$
$$\color{red}\text{Do firmware có một số vấn đề nên có hiện tượng tự khởi động lại.}$$

$$\color{red}\text{Эта программа всё ещё находится на стадии бета-тестирования.}$$
$$\color{red}\text{Из-за некоторых проблем в прошивке возникает проблема автоматической перезагрузки.}$$
<p align="center"><small>By using this firmware, you can get the feel of Bruce, and the biggest update is coming in the future.</small></p>
<p align="center"><small>Sử dụng firmware này, bạn có thể cảm nhận được Bruce, và bản cập nhật lớn nhất sẽ đến trong tương lai.</small></p>
<p align="center">Code by: Enzo DIY, Hackthon, Razer DIY</p>

<p align="center">
  <img src="images/bruce-logo.png" alt="Bruce logo" width="360">
</p>

<p align="center">
  <a href="https://github.com/umtan234/Bruce-ESP32-C3/releases/latest"><img src="https://img.shields.io/badge/Download-Latest%20Release-2ea44f?style=for-the-badge&logo=github" alt="Download Latest Release"></a>
</p>

<h1 align="center">Bruce ESP32-C3 v1.17 Beta — Latest</h1>

<p align="center">
  Latest Bruce firmware v1.17 Beta for ESP32-C3 with SSD1306 128×64 OLED.<br>
  Pure Bruce UI, boot animation and menu.
</p>

<p align="center">
  <img src="images/device-shark-logo.jpg" alt="Bruce boot logo on device" width="360">
  <img src="images/device-boot.jpg" alt="Bruce 1.17 boot screen" width="360">
</p>

## 🎬 Video

**[▶ Watch the video on Facebook — Esp32 c3 mini Bruce + 0.96 oled](https://m.facebook.com/groups/1405728658255539/permalink/1589455223216214/?ref=share&mibextid=NOb6eG)**

Demo video of Bruce running on ESP32-C3 with a 0.96" OLED, posted by Imran Hasan in the Embedded & IoT Community / BD-VN-PH Facebook group.

## Features

- WiFi
- Bluetooth
- RF
- IR
- Other
- Config

## Boot Animations

**Bruce boot animation:**

![Bruce shark boot animation](images/bruce-shark-animation.gif)



## Hardware

| Component | Detail |
|---|---|
| MCU | ESP32-C3 SuperMini |
| Display | SSD1306 128×64 OLED (I2C, 0x3C) |
| RF | CC1101 433 MHz |
| Others | IR TX LED, buzzer, 3 buttons |




## Wiring

![Wiring diagram](images/17d6c496cdc04ca69f365d17f5a567f9.webp)

```text
ESP32-C3 Super Mini — Easy Wiring
─────────────────────────────────

OLED (0.96" SSD1306):
  GND  -> GND
  VCC  -> 3.3V
  SCL  -> GPIO9
  SDA  -> GPIO8

Buttons (NO resistor needed):
  UP   -> GPIO1  &  GND
  OK   -> GPIO2  &  GND   (hold 0.7s = Back)
  DOWN -> GPIO3  &  GND

IR RX:
  GND  -> GND
  VCC  -> 3.3V
  OUT  -> GPIO0

IR TX (simple):
  GPIO21 --[330Ω]--> IR LED (+)
  IR LED (-)       -> GND

IR TX (strong with 2N2222):
  5V/VIN --[33Ω]---> IR LED (+)
  IR LED (-)       -> Collector
  GPIO21 --[330Ω]--> Base
  GND              -> Emitter

nRF24L01 (3.3V ONLY):
  GND  -> GND
  VCC  -> 3.3V (+ 10µF–100µF cap)
  CE   -> GPIO10
  CSN  -> GPIO7
  SCK  -> GPIO4
  MOSI -> GPIO6
  MISO -> GPIO5
  IRQ  -> empty

CC1101 (3.3V ONLY):
  GND  -> GND
  VCC  -> 3.3V
  GDO0 -> GPIO10
  CSN  -> GPIO7
  SCK  -> GPIO4
  MOSI -> GPIO6
  MISO -> GPIO5
  GDO2 -> GPIO20 (optional)

SD Card (SPI):
  GND  -> GND
  VCC  -> 3.3V
  CS   -> GPIO20
  SCK  -> GPIO4
  MOSI -> GPIO6
  MISO -> GPIO5

PN532 / RC522 (SPI):
  GND  -> GND
  VCC  -> 3.3V (RC522: NOT 5V)
  CS   -> GPIO7
  SCK  -> GPIO4
  MOSI -> GPIO6
  MISO -> GPIO5

PN532 (I2C):
  GND  -> GND
  VCC  -> 3.3V
  SDA  -> GPIO8
  SCL  -> GPIO9

RF 433MHz (1-pin):
  TX   -> GPIO10
  RX   -> GPIO20
  GND  -> GND

GPS / UART / CH9329:
  TX   -> GPIO20 (ESP RX)
  RX   -> GPIO10 (ESP TX)
  GND  -> GND
```

## Controls

- **Left / Right** — Navigate
- **Center** — Select
- **Center (long press)** — Back

## Flashing

Flash the latest single merged file [`firmware.bin`](firmware.bin) at offset **0x0**:

**Flashing offset: `0x0`** — single file only, no separate bootloader/partitions files needed.

```bash
nrflash write --chip esp32c3 '0x0000:firmware.bin' --verify
```

For web flashing, use the [Dănutz - DIY](https://danutz-diy.com/) tool.

## Extra Firmware (Watch Style)

Extra watch-style firmware for the same device — flash at offset **0x0** like the main file:

| File | Description |
|---|---|
| [`firmware.bin`](firmware.bin) | **Latest** Bruce ESP32-C3 v1.17 Beta firmware for ESP32-C3 with SSD1306 OLED |
| [`BrucOled-beta.bin`](BrucOled-beta.bin) | Old Bruce firmware (1.17 style) for ESP32-C3 with SSD1306 OLED |

Note: `firmware.bin` is the latest v1.17 Beta build. Flash it at offset **0x0**.

---

Based on official [Bruce](https://github.com/pr3y/Bruce) by pr3y.
Ported for ESP32-C3 SuperMini + SSD1306 OLED by **HACKTHON (IMRAN)**.

Credit: [DevEclipse1](https://github.com/DevEclipse1)
