#include "buttontest.h"

static void drawButton(Adafruit_SSD1306& display, uint8_t x, uint8_t y,
                       bool pressed, uint8_t w = 20, uint8_t h = 20,
                       uint8_t radius = 5) {
    if (pressed) {
        display.fillRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    } else {
        display.drawRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    }
}

void ButtonTest::update(const InputManager& input, uint32_t) {}
