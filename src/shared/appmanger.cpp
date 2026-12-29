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
    if (current_app != nullptr) {
        current_app->update(input, delta_ms);
    }
}

void AppManager::draw(Adafruit_SSD1306& display) const {
    if (current_app != nullptr) {
        current_app->draw(display);
    }
}
