
#include "tictactoe.h"

void TicTacToe::enter() {}

void TicTacToe::update(const InputManager& input, uint32_t delta_ms) {}

void TicTacToe::draw(Adafruit_SSD1306& display) const {}

void TicTacToe::reset() {}

void TicTacToe::checkWin() {
    if (moves <= 4) return;
}

void TicTacToe::drawMark(Adafruit_SSD1306& display, uint8_t col, uint8_t row,
                         uint8_t mark) const {}
