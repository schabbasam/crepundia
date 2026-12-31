#pragma once

#include "shared/app.h"

class Tetris : public App {
   public:
    void enter() override;
    void exit() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "Tetris"; }
    const char* description() const override {
        return "single player tetris game in portrait mode (please rotate the "
               "device)";
    }

   private:
    enum Status { Playing, Clearing, Paused, GameOver };

    Status status;

    uint32_t score;
    uint8_t level;
    uint32_t high_score;

    // playfield
    uint8_t board[20][10];

    uint8_t piece[4][4];
    uint8_t rotation;

    // must be signed because they might be negative
    int8_t piece_x;
    int8_t piece_y;

    uint8_t next_piece[4][4];

    // bitmask for full rows
    uint32_t full_rows;

    uint32_t drop_ms;
    uint32_t move_ms;
    uint32_t clear_ms;
};
