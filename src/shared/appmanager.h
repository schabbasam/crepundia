#pragma once

#include "app.h"

class AppManager {
   public:
    // switch to another app
    void switchTo(App* nextApp);

    void update(const InputManager& input, uint32_t delta_ms);
    void draw(Adafruit_SSD1306& display) const;

   private:
    // pointer to the currently active app
    // nullptr means no app is active
    App* current_app = nullptr;
};
