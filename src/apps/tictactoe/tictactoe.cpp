
#include "tictactoe.h"

#include "shared/gfx.h"

static int16_t cellX(uint8_t col) { return 40 + col * 16; }
static int16_t cellY(uint8_t row) { return 14 + row * 16; }

void TicTacToe::enter() { reset(); }

void TicTacToe::update(const InputManager& input, uint32_t delta_ms) {}

void TicTacToe::draw(Adafruit_SSD1306& display) const {
    for (uint8_t i = 0; i <= 3; i++) {
        gfx::line(display, cellX(i), 14, cellX(i), 62, 1, 1.0f);
        gfx::line(display, 40, cellY(i), 88, cellY(i), 1, 1.0f);
    }
}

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

static void evaluateWin(uint8_t player) {}

void TicTacToe::checkWin() {
    if (moves < 5) return;

    // check all rows
    for (uint8_t r = 0; r < 3; r++) {
        if (board[r][0] != 0 && board[r][1] == board[r][0] &&
            board[r][2] == board[r][0]) {
            if (board[r][0] == 1) {
                status = Status::XWins;
            } else {
                status = Status::OWins;
            }
            return;
        }
    }

    // check all columns
    for (uint8_t c = 0; c < 3; c++) {
        if (board[0][c] != 0 && board[1][c] == board[0][c] &&
            board[2][c] == board[0][c]) {
            if (board[0][c] == 1) {
                status = Status::XWins;
            } else {
                status = Status::OWins;
            }
            return;
        }
    }

    // check both diagonals
}

void TicTacToe::drawMark(Adafruit_SSD1306& display, uint8_t col, uint8_t row,
                         uint8_t mark) const {}
