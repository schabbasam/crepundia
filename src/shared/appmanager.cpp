#include "appmanager.h"

void AppManager::switchTo(App* next_app) {
    // nothing to do if requested app is already active
    if (current_app == next_app) return;

    // close the previous app
    if (current_app != nullptr) {
        current_app->exit();
    }

    // set and initialize new app
    current_app = next_app;

    if (current_app != nullptr) {
        current_app->enter();
    }
}

void AppManager::update(const InputManager& input, uint32_t delta_ms) {
    if (current_app == nullptr) return;

    // long press to return to menu
    const bool holding_back =
        input.pressed(Button::A) && input.pressed(Button::C);

    if (menu_app != nullptr && current_app != menu_app && holding_back) {
        back_hold_ms += delta_ms;
        if (back_hold_ms >= BACK_HOLD_MS) {
            back_hold_ms = 0;
            switchTo(menu_app);
            return;
        }
    } else {
        back_hold_ms = 0;
    }

    current_app->update(input, delta_ms);
}

void AppManager::draw(Adafruit_SSD1306& display) const {
    if (current_app != nullptr) {
        current_app->draw(display);
    }
}
