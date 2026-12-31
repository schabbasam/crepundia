
#include "tetris.h"

#include "pieces.h"
#include "shared/storage.h"

void Tetris::resetGame() {
    score = 0;
    level = 1;

    score_ms = 0;
    drop_ms = 0;
    move_ms = 0;

    rotation = 0;
    piece_x = 4;
    piece_y = 0;

    // reset each field on the board
    for (uint8_t r = 0; r < BOARD_ROWS; r++) {
        for (uint8_t c = 0; c < BOARD_COLS; c++) {
            board[r][c] = 0;
        }
    }

    // pick the first next piece
    uint8_t next = esp_random() % 7;
    spawnPiece();
}

void Tetris::enter() {
    high_score = loadHighScore("tetris");
    resetGame();
}

void Tetris::exit() {
    if (new_best) saveHighScore("tetris", high_score);
}

void Tetris::update(const InputManager& input, uint32_t delta_ms) {}

void Tetris::draw(Adafruit_SSD1306& display) const {}

void Tetris::spawnPiece() {}
