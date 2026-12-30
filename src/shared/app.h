#pragma once

#include <Adafruit_SSD1306.h>
#include <Arduino.h>

#include "input.h"

// virtual interface, every app class will inherit from it
// virtual = can/should be overwritten
class App {
   public:
    // this is the destructor
    virtual ~App() = default;

    // title and description getters for menu
    virtual const char* title() const = 0;
    virtual const char* description() const = 0;

    // called every frame to handle logic and input
    virtual void update(const InputManager& input, uint32_t delta_ms) = 0;

    // = 0 means the class must exist and be implemented
    // virtual void update(const Input& input, uint32_t delta) = 0;
    virtual void draw(Adafruit_SSD1306& display) const = 0;

    // called when the app becomes active
    virtual void enter() {}

    // called when the app is closed
    virtual void exit() {}
};
