
#include "tetris.h"

#include "pieces.h"
#include "shared/storage.h"

void Tetris::resetGame() {}

void Tetris::enter() {
    resetGame();
    high_score = loadHighScore("tetris");
}

void Tetris::exit() {
    if (new_best) saveHighScore("tetris", score);
}

void spawnPiece(Adafruit_SSD1306& display, uint8_t piece[4][4]) {}
