
#pragma once

#include "shared/app.h"

class TicTacToe : public App {
   public:
    void enter() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "TicTacToe"; }
    const char* description() const override {
        return "simple tictactoe game for two players";
    }

    enum class Status : uint8_t { Playing, XWins, OWins, Draw };

   private:
    // 0 = empty, 1 = X, 2 = O
    uint8_t board[3][3] = {};

    // 0..2 (row and column)
    uint8_t cursor_x = 1;
    uint8_t cursor_y = 1;

    // number of marks on the board
    uint8_t moves = 0;
    uint32_t ring_ms = 0;

    // randomized starter
    uint8_t starter = 1;

    uint8_t wins_x = 0;
    uint8_t wins_o = 0;

    // endpoints of the win line in pixels
    int16_t win_x0 = 0;
    int16_t win_y0 = 0;
    int16_t win_x1 = 0;
    int16_t win_y1 = 0;

    Status status = Status::Playing;

    // animation progress
    float grid_v = 0.0f;             // horizontal lines
    float grid_h = 0.0f;             // vertical lines
    float mark_progress[3][3] = {};  // one per call
    float win_progress = 0.0f;       // win line

    uint8_t currentPlayer() const {
        return (moves % 2 == 0) ? starter : static_cast<uint8_t>(3 - starter);
    }
    void reset();
    void checkWin();
    void drawMark(Adafruit_SSD1306& display, uint8_t col, uint8_t row,
                  uint8_t mark, float progress) const;
};
