#include "input.h"

#include "config.h"

uint8_t InputManager::index(Button button) {
    return static_cast<uint8_t>(button);
}

void InputManager::update() {
    for (uint8_t i = 0; i < index(Button::COUNT); i++) {
        // update the Bounce2 and read its state
        buttons[i].update();

        states[i].pressed = buttons[i].isPressed();
        states[i].justPressed = buttons[i].pressed();
        states[i].justReleased = buttons[i].released();
    }
}
