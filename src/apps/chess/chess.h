#pragma once

#include "config.h"
#include "shared/app.h"

class Chess : public App {
   public:
    void enter() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "chess"; }
    const char* description() const override {
        return "two player chess, bot might be added later";
    }
};
