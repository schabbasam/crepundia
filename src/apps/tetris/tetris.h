#pragma once

#include "shared/app.h"

class Tetris : public App {
   public:
    void enter() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "Tetris"; }
    const char* description() const override {
        return "single player tetris game in portrait mode (please rotate the "
               "device)";
    }

   private:
    enum Status { Playing, Clearing, Paused, GameOver };

    // playfield
    uint8_t board[20][10] = {};
};
