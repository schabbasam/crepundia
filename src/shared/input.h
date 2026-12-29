#pragma once

#include <Arduino.h>
#include <Bounce2.h>

enum class Button {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    A,
    B,
    C,
    COUNT,
};

// justPressed and justReleased are useful
// because things like menus would need
struct ButtonState {
    bool pressed = false;
    bool justPressed = false;
    bool justReleased = false;
};

class InputManager {
   public:
    void update();
    void begin();

    // const promises that the function won't change InputManager
    bool pressed(Button button) const;
    bool justPressed(Button button) const;
    bool justReleased(Button button) const;

   private:
    // one Bounce2 object and one ButtonState per button
    // explicitly turn enum value (int) into array index
    ButtonState states[static_cast<uint8_t>(Button::COUNT)];
    Bounce2::Button buttons[static_cast<uint8_t>(Button::COUNT)];

    static uint8_t index(Button button);
};
