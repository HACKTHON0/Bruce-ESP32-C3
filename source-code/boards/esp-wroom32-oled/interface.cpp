#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include <Wire.h>
#include <globals.h>
#include <interface.h>

#ifndef BTN_UP
#define BTN_UP 32
#endif
#ifndef BTN_OK
#define BTN_OK 33
#endif
#ifndef BTN_DOWN
#define BTN_DOWN 25
#endif

#define BTN_ACTIVE LOW

/***************************************************************************************
** Function name: _setup_gpio()
** Description:   Configure ESP32-WROOM-32 + SSD1306 OLED + 3 Buttons + IR TX/RX
***************************************************************************************/
void _setup_gpio() {
    // Display orientation: native 128x64 landscape
    bruceConfigPins.rotation = 0;

    // I2C bus shared by SSD1306 OLED (SDA=GPIO21, SCL=GPIO22)
    bruceConfigPins.i2c_bus = {(gpio_num_t)OLED_SDA, (gpio_num_t)OLED_SCL};
    bruceConfigPins.sys_i2c = {(gpio_num_t)OLED_SDA, (gpio_num_t)OLED_SCL};
    setSysI2CBus(&Wire);

    // Infrared pins (active HIGH NPN 2N2222 / direct 330 Ohm LED on GPIO26, IR RX on GPIO27)
    bruceConfigPins.irTx = 26;
    bruceConfigPins.irRx = 27;
    pinMode(bruceConfigPins.irTx, OUTPUT);
    digitalWrite(bruceConfigPins.irTx, LED_OFF);
    pinMode(bruceConfigPins.irRx, INPUT);

    // Non-conflicting safe GPIO defaults for optional add-on modules
    bruceConfigPins.rfTx = 4;
    bruceConfigPins.rfRx = 14;
    bruceConfigPins.uart_bus = {(gpio_num_t)16, (gpio_num_t)17};   // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)16, (gpio_num_t)17};    // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)16, (gpio_num_t)17}; // rx, tx
    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)5};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)5};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)5, (gpio_num_t)4, (gpio_num_t)15
    };
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)5, (gpio_num_t)4
    };
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)13
    };

    // 3 navigation buttons wired to GND with internal pull-up resistors
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);

    // Monochrome OLED defaults: bright white foreground on pure black background
    bruceConfig.priColor = TFT_WHITE;
    bruceConfig.secColor = TFT_LIGHTGREY;
    bruceConfig.bgColor = TFT_BLACK;
    bruceConfig.colorInverted = 0;
}

/***************************************************************************************
** Function name: _post_setup_gpio()
** Description:   Ensure buttons remain INPUT_PULLUP and IR TX stays idle after init
***************************************************************************************/
void _post_setup_gpio() {
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(bruceConfigPins.irTx, OUTPUT);
    digitalWrite(bruceConfigPins.irTx, LED_OFF);
}

/*********************************************************************
** Function: _setBrightness
** Description: Map 0..100% brightness to SSD1306 hardware contrast/sleep
**********************************************************************/
void _setBrightness(uint8_t brightval) {
    if (brightval == 0) {
        tft.sleep(true);
        return;
    }
    tft.sleep(false);
    if (brightval > 100) brightval = 100;
    uint8_t contrast = static_cast<uint8_t>((brightval * 255U) / 100U);
    if (contrast < 5) contrast = 5;
    tft.setContrast(contrast);
}

/*********************************************************************
** Function: InputHandler
** Description: 3-button handler (INPUT_PULLUP, active LOW to GND)
**   UP   (GPIO32): Prev / Up
**   DOWN (GPIO25): Next / Down
**   OK   (GPIO33): Short press = Select/OK, Long press (>=700ms) = Esc/Back
**   UP + DOWN together: Esc/Back
**********************************************************************/
void InputHandler(void) {
    static unsigned long lastEventMs = 0;
    static unsigned long lastFlushMs = 0;
    static unsigned long okDownMs = 0;
    static bool okHeld = false;
    static bool okEscFired = false;

    const unsigned long now = millis();

    // Periodically push dirty framebuffer to SSD1306 so all live modules animate smoothly
    if (now - lastFlushMs >= 25) {
        lastFlushMs = now;
        tft.flushIfDirty();
    }

    const bool upDown = (digitalRead(BTN_UP) == BTN_ACTIVE);
    const bool okDown = (digitalRead(BTN_OK) == BTN_ACTIVE);
    const bool dnDown = (digitalRead(BTN_DOWN) == BTN_ACTIVE);

    // Handle OK button short-press vs long-press (Back/ESC) cleanly
    if (okDown) {
        if (!okHeld) {
            okHeld = true;
            okDownMs = now;
            okEscFired = false;
            if (wakeUpScreen()) {
                okEscFired = true; // consume wake press
                return;
            }
        } else if (!okEscFired && (now - okDownMs >= 700)) {
            okEscFired = true;
            lastEventMs = now;
            AnyKeyPress = true;
            EscPress = true;
            return;
        }
    } else if (okHeld) {
        okHeld = false;
        if (!okEscFired && (now - okDownMs >= 20)) {
            lastEventMs = now;
            AnyKeyPress = true;
            SelPress = true;
            return;
        }
        okEscFired = false;
    }

    if (now - lastEventMs < 180 && !LongPress) return;

    // Chord: UP + DOWN simultaneously -> Back / ESC
    if (upDown && dnDown) {
        lastEventMs = now;
        if (wakeUpScreen()) return;
        AnyKeyPress = true;
        EscPress = true;
        return;
    }

    if (upDown) {
        lastEventMs = now;
        if (wakeUpScreen()) return;
        AnyKeyPress = true;
        PrevPress = true;
        return;
    }

    if (dnDown) {
        lastEventMs = now;
        if (wakeUpScreen()) return;
        AnyKeyPress = true;
        NextPress = true;
        return;
    }
}

void powerOff() {
    tft.sleep(true);
    esp_deep_sleep_start();
}

void goToDeepSleep() {
    tft.sleep(true);
    esp_deep_sleep_start();
}

void checkReboot() {}
