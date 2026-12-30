#pragma once

#include "shared/app.h"

class Home : public App {
   public:
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "crepundia"; }
    const char* description() const override {
        return "use LEFT and RIGHT to choose an app. press C to select. long "
               "press A + C to return.";
    }
};
