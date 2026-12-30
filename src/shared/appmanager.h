#pragma once

#include "app.h"

class AppManager {
   public:
    // switch to another app
    void switchTo(App* nextApp);

    // tell the mango which app is the main menu
    void setMenu(App* menu) { menu_app = menu; }

    void update(const InputManager& input, uint32_t delta_ms);
    void draw(Adafruit_SSD1306& display) const;

   private:
    static constexpr uint32_t BACK_HOLD_MS = 500;

    // pointer to the currently active app
    // nullptr means no app is active
    App* current_app = nullptr;

    // app that A + C long press returns to
    App* menu_app = nullptr;

    // how long they have been held together so far
    uint32_t back_hold_ms = 0;
};
