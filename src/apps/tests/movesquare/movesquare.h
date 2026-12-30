#pragma once

#include "shared/app.h"

class MoveSquare : public App {
   public:
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    // used to center the square
    void enter() override;

    const char* title() const override { return "move square"; }
    const char* description() const override {
        return "move a little square around. also warps through edges.";
    }

   private:
    static constexpr float SQUARE_SIZE = 20.0f;
    static constexpr float SPEED = 60.0f;

    float square_x = 0.0f;
    float square_y = 0.0f;
};
