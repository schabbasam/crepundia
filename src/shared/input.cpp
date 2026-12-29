#include "input.h"

#include "../../include/config.h"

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

void InputManager::begin() {
    for (uint8_t i = 0; i < index(Button::COUNT); i++) {
        buttons[i].attach(BTN_PINS[i], INPUT_PULLUP);
        buttons[i].interval(DEBOUNCE_MS);
        buttons[i].setPressedState(LOW);
    }
}

// getter functions
bool InputManager::pressed(Button button) const {
    return states[index(button)].pressed;
}

bool InputManager::justPressed(Button button) const {
    return states[index(button)].justPressed;
}

bool InputManager::justReleased(Button button) const {
    return states[index(button)].justReleased;
}
