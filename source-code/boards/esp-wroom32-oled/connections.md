# Hackthon-DiY — ESP32-WROOM-32 + 0.96" SSD1306 OLED

```text
                         ESP32 WROOM-32
                    ┌─────────────────────┐
 OLED VCC ──────────┤ 3V3                 │
 OLED GND ──────────┤ GND                 │
 OLED SDA ──────────┤ GPIO21              │
 OLED SCL ──────────┤ GPIO22              │
                    │                     │
 BUTTON UP ─────────┤ GPIO32              │
 BUTTON OK ─────────┤ GPIO33              │
 BUTTON DOWN ───────┤ GPIO25              │
                    │                     │
 IR RX OUT ─────────┤ GPIO27              │
 IR TX ──[330Ω]─────┤ GPIO26              │
                    └─────────────────────┘

3 button-er onno leg ─────────────── GND  (INPUT_PULLUP enabled)
IR RX VCC ────────────────────────── 3V3
IR RX GND ────────────────────────── GND
```

## Strong IR TX Driver (2N2222 NPN, Active HIGH)

```text
5V/VIN ──[33Ω]── IR LED (+)
                 IR LED (-) ── 2N2222 Collector
GPIO26 ──[330Ω]────────────── 2N2222 Base
GND ───────────────────────── 2N2222 Emitter
```

## Button Controls

- **UP (GPIO32)**: Previous / Up
- **DOWN (GPIO25)**: Next / Down
- **OK (GPIO33)**: Short press = Select / Enter
- **OK (GPIO33) Hold ≥ 0.7s**: Back / ESC
- **UP + DOWN together**: Back / ESC
- **Boot screen**: Press any button to skip boot animation
