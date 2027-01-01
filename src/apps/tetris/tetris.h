#pragma once

#include "config.h"
#include "shared/app.h"

class Tetris : public App {
   public:
    void enter() override;
    void exit() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "Tetris"; }
    const char* description() const override {
        return "classic single player game with falling blocks ";
    }

   private:
    enum Status { Playing, Clearing, Paused, GameOver };

    Status status = Status::Playing;

    uint32_t score, high_score, lines;
    uint8_t level;
    bool new_best = false;  // only then high_score updates

    // playfield

    // the top left corner of a cell
    static uint8_t cellX(uint8_t col) { return col * CELL; }
    static uint8_t cellY(uint8_t row) { return row * CELL; }

    static constexpr uint8_t BOARD_COLS = 20;
    static constexpr uint8_t BOARD_ROWS = 15;

    // constants for everything to keep all settings at one place
    // and reduce hard coded values
    static constexpr uint8_t FRAME_PAD = 1;
    static constexpr uint8_t PANEL_GAP = 2;

    static constexpr uint8_t TEXT_W = 6;
    static constexpr uint8_t TEXT_H = 8;

    static constexpr uint8_t CELL = 4;          // block + 1px gap
    static constexpr uint8_t BLOCK = CELL - 1;  // visible 3x3 block
    static constexpr uint8_t BOARD_W = BOARD_COLS * CELL;

    uint8_t board[BOARD_ROWS][BOARD_COLS];
    uint8_t piece[4][4];
    uint8_t next_piece[4][4];
    uint8_t rotation;

    // index 0..6 for type
    uint8_t piece_type, next_type;

    // must be signed because they might be negative
    int8_t piece_x, piece_y;

    // bitmask for full rows
    uint32_t full_rows;

    // score increments each second
    uint32_t drop_ms, move_ms, clear_ms, score_ms;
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

    void stepDown();
    void hardDrop();

    // draw things, draw() will pass down the display
    void drawBoard(Adafruit_SSD1306& display) const;
    void drawShape(Adafruit_SSD1306& display, int8_t x, int8_t y,
                   const uint8_t shape[4][4]) const;
    void drawBlock(Adafruit_SSD1306& display, uint8_t x,
                   uint8_t y) const;  // just a single square piece
    void drawPanel(Adafruit_SSD1306& display) const;  // score, next piece etc.
    void drawOverlay(Adafruit_SSD1306& display) const;
};
