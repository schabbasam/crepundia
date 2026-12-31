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

    uint32_t score, high_score, lines;
    uint8_t level;
    bool new_best;  // only then high_score updates

    // playfield
    uint8_t board[20][10];
    uint8_t piece[4][4];
    uint8_t next_piece[4][4];
    uint8_t rotation;

    // must be signed because they might be negative
    int8_t piece_x;
    int8_t piece_y;

    // bitmask for full rows
    uint32_t full_rows;

    uint32_t drop_ms, move_ms, clear_ms;
    int8_t move_dir;

    // functions
    void resetGame();
    void findFullRows();
    void removeFullRows();
    uint32_t dropInterval() const;

    // piece functions
    void spawnPiece();
    bool canPlace(int8_t x, int8_t y, const uint8_t shape[4][4]) const;
    void rotate();
    void lock();

    // draw things
    void drawBoard() const;
    void drawShape(int8_t x, int8_t y, const uint8_t shape[4][4]) const;
    void drawBlock(uint8_t x, uint8_t y) const;  // just a single square piece
    void drawPanel() const;                      // score, next piece etc.
    void drawOverlay() const;
};
