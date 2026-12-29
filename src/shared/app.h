
#include <Arduino.h>

#include "input.h"

// virtual interface, every app class will inherit from it
// virtual = can/should be overwritten
class App {
   public:
    // this is the destructor
    virtual ~App() = default;

    // = 0 means the class must exist and be implemented
    // virtual void update(const Input& input, uint32_t delta) = 0;
    virtual void draw() = 0;

    virtual void enter() {}
    virtual void exit() {}
};
