
#pragma once

#include "shared/app.h"

class Demo : public App {
   public:
    void enter() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "demo"; }
    const char* description() const override {
        return "test gfx functions and storage";
    }

   private:
    // gfx timers
    float progress = 0.0f;
    uint32_t ring_ms = 0;

    // two pages, for gfx and storage
    uint8_t page = 0;
    uint32_t score = 0;
    uint32_t best = 0;
};
