#pragma once

#include "shared/appmanager.h"

class Menu : public App {
   public:
    // constructor with all apps
    Menu(AppManager& manager, App& home, App& button_test, App& move_square);

    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

   private:
    AppManager& manager;

    static constexpr uint8_t APP_COUNT = 3;

    // pointers to all available apps
    App* apps[APP_COUNT];

    uint8_t selected_index = 0;
};
