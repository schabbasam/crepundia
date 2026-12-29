#include "buttontest.h"

// static = only usable in this file
static void drawButton(Adafruit_SSD1306& display, uint8_t x, uint8_t y,
                       bool pressed, uint8_t w = 20, uint8_t h = 20,
                       uint8_t radius = 5) {
    if (pressed) {
        display.fillRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    } else {
        display.drawRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    }
}

// read and store state of all buttons
// the second argument delta_ms is not needed right now
void ButtonTest::update(const InputManager& input, uint32_t) {
    for (uint8_t i = 0; i < static_cast<uint8_t>(Button::COUNT); i++) {
        Button button = static_cast<Button>(i);
        button_pressed[i] = input.pressed(button);
    }
}

void ButtonTest::draw(Adafruit_SSD1306& d) const {
    drawButton(d, 33, 1, button_pressed[static_cast<uint8_t>(Button::UP)]);
    drawButton(d, 33, 43, button_pressed[static_cast<uint8_t>(Button::DOWN)]);
    drawButton(d, 12, 22, button_pressed[static_cast<uint8_t>(Button::LEFT)]);
    drawButton(d, 54, 22, button_pressed[static_cast<uint8_t>(Button::RIGHT)]);

    drawButton(d, 96, 1, button_pressed[static_cast<uint8_t>(Button::A)]);
    drawButton(d, 96, 22, button_pressed[static_cast<uint8_t>(Button::B)]);
    drawButton(d, 96, 43, button_pressed[static_cast<uint8_t>(Button::C)]);
}
