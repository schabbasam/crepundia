#pragma once

#include "shared/app.h"

class ButtonTest : public App {
   public:
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "button test"; }
    const char* description() const override {
        return "test if all buttons work";
    }

   private:
    bool button_pressed[static_cast<uint8_t>(Button::COUNT)] = {};
};
