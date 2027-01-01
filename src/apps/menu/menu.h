#pragma once

#include "shared/appmanager.h"

class Menu : public App {
   public:
    // constructor with all apps
    Menu(AppManager& manager, App& home, App& button_test, App& move_square,
         App& demo, App& tictactoe, App& tetris, App& chess);

    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    // because these two functions are pure virtual,
    // we have to implement them even if they are unnecessary
    const char* title() const override { return "menu"; }
    const char* description() const override { return ""; }

   private:
    AppManager& manager;

    static constexpr uint8_t APP_COUNT = 7;

    // pointers to all available apps
    App* apps[APP_COUNT];

    uint8_t selected_index = 0;
};
