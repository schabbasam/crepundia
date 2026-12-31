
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
    next_type = esp_random() % 7;
    // TODO select a random next_piece here?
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

void Tetris::spawnPiece() {
    for (uint8_t r = 0; r < 4; r++) {
        for (uint8_t c = 0; c < 4; c++) {
            piece[r][c] = next_piece[r][c];
        }
    }
    piece_type = next_type;

    rotation = 0;
    piece_x = 4;
    piece_y = 0;

    next_type = esp_random() % 7;

    for (uint8_t r = 0; r < 4; r++) {
        for (uint8_t c = 0; c < 4; c++) {
            next_piece[r][c] = PIECES[next_type][0][r][c];
        }
    }

    if (!canPlace(piece_x, piece_y, piece)) {
        status = Status::GameOver;
    }
}
