
#pragma once

#include "shared/app.h"

class TicTacToe : public App {
   public:
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "TicTacToe"; }
    const char* description() const override {
        return "simple tictactoe game for two players";
    }
};
