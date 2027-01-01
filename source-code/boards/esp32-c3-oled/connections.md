# Enzo dev and H6 — ESP32-C3 Super Mini + 0.96" SSD1306 OLED

## Core Wiring (Exact Pinout)

```text
0.96" OLED (SSD1306)    ESP32-C3 Super Mini
────────────────────    ───────────────────
GND               ────  GND
VCC               ────  3.3V
SCL               ────  GPIO9 (D9)
SDA               ────  GPIO8 (D8)

3 BUTTONS               ESP32-C3 Super Mini
─────────               ───────────────────
UP                ────  GPIO1 (other leg -> GND)
OK                ────  GPIO2 (other leg -> GND, hold 0.7s = Back)
DOWN              ────  GPIO3 (other leg -> GND)

IR TX                   ESP32-C3 Super Mini
─────                   ───────────────────
GND               ────  GND
SIGNAL            ────  GPIO21 (via 330R resistor / 2N2222 base)

IR RX                   ESP32-C3 Super Mini
─────                   ───────────────────
GND               ────  GND
VCC               ────  3.3V
SIGNAL            ────  GPIO0
```

## Optional Modules (Free Pins)

```text
nRF24L01                ESP32-C3 Super Mini
────────                ───────────────────
GND               ────  GND
VCC               ────  3.3V (NOT 5V, add 10uF-100uF cap)
CE                ────  GPIO10
CSN               ────  GPIO7
SCK               ────  GPIO4
MOSI              ────  GPIO6
MISO              ────  GPIO5
IRQ               ────  NC

CC1101                  ESP32-C3 Super Mini
──────                  ───────────────────
GND               ────  GND
VCC               ────  3.3V (NOT 5V)
GDO0 (TX/RX)      ────  GPIO10
CSN               ────  GPIO7
SCK               ────  GPIO4
MOSI              ────  GPIO6
MISO              ────  GPIO5
GDO2 (optional)   ────  GPIO20

SD CARD (SPI)           ESP32-C3 Super Mini
─────────────           ───────────────────
GND               ────  GND
VCC               ────  3.3V
CS                ────  GPIO20
SCK               ────  GPIO4
MOSI              ────  GPIO6
MISO              ────  GPIO5

PN532 / RC522 (SPI)     ESP32-C3 Super Mini
───────────────────     ───────────────────
GND               ────  GND
VCC               ────  3.3V (NOT 5V on RC522)
SS / CS           ────  GPIO7
SCK               ────  GPIO4
MOSI              ────  GPIO6
MISO              ────  GPIO5

RF 433MHz (1-pin)       ESP32-C3 Super Mini
─────────────────       ───────────────────
TX DATA           ────  GPIO10
RX DATA           ────  GPIO20
GND               ────  GND
```

## Flashing (Offset `0x0`!)

```bash
esptool.py --chip esp32c3 --baud 460800 write_flash -z 0x0 Enzo-dev-ESP32-C3-OLED-FLASH-0x0.bin
```

- WebUI Login: `admin` / `bruce`
- WiFi AP: `Enzo dev and H6` / `enzodev1`
- Note: Do **not** hold the **OK (GPIO2)** button while powering on/resetting, as GPIO2 is an ESP32-C3 boot strapping pin.
