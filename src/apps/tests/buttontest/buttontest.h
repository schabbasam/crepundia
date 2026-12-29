#pragma once

#include "shared/app.h"

class ButtonTest : public App {
   public:
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

   private:
    bool button_pressed[static_cast<uint8_t>(Button::COUNT)] = {};
};
