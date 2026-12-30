
#include "tictactoe.h"

void TicTacToe::enter() { reset(); }

void TicTacToe::update(const InputManager& input, uint32_t delta_ms) {}

void TicTacToe::draw(Adafruit_SSD1306& display) const {}

void TicTacToe::reset() {
    // reset board
    for (uint8_t row = 0; row < 3; row++) {
        for (uint8_t col = 0; col < 3; col++) {
            board[row][col] = 0;
        }
    }

    cursor_x = 1;
    cursor_y = 1;

    moves = 0;
    ring_ms = 0;

    win_x0 = 0;
    win_y0 = 0;
    win_x1 = 0;
    win_y1 = 0;

    status = Status::Playing;
}

void TicTacToe::checkWin() {
    if (moves < 5) return;
}

void TicTacToe::drawMark(Adafruit_SSD1306& display, uint8_t col, uint8_t row,
                         uint8_t mark) const {}
