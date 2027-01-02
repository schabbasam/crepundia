#pragma once

#include "config.h"
#include "shared/app.h"

class Chess : public App {
   public:
    void enter() override;
    void update(const InputManager& input, uint32_t delta_ms) override;
    void draw(Adafruit_SSD1306& display) const override;

    const char* title() const override { return "chess"; }
    const char* description() const override {
        return "two player chess, bot might be added later";
    }

   private:
    enum Status { Playing, Check, Checkmate, Stalemate };
    // you can access them with numbers, empty = 0
    enum Piece : uint8_t { Empty, Pawn, Knight, Bishop, Rook, Queen, King };

    // same as in Button enum in input.h
    enum Direction : uint8_t { UP, DOWN, LEFT, RIGHT };

    Status status = Status::Playing;

    static uint8_t coord(uint8_t idx) { return idx * 8; }
    static uint8_t coordX(uint8_t idx) { return (idx % 8) * 8; }
    static uint8_t coordY(uint8_t idx) { return (idx / 8) * 8; }

    static constexpr uint8_t BACK_ROW[8]{Rook, Knight, Bishop, Queen,
                                         King, Bishop, Knight, Rook};

    void reset();

    // the board will have values between -6..6, 0 = empty,
    // positive numbers are black, negative white
    int8_t board[64];

    // better than naming it just turn and guess what was what
    bool white_turn;

    uint8_t cursor;   // 0..63
    int8_t selected;  // -1 = none, else 0..63

    // animation and movement values
    uint32_t ring_ms;
    uint32_t move_ms[4] = {};
    bool repeating[4] = {};

    // drawing functions
    void drawBoard(Adafruit_SSD1306& display) const;
    void drawPiece(Adafruit_SSD1306& display, uint8_t sq, int8_t piece) const;
    void drawIndicator(Adafruit_SSD1306& display, uint8_t sq) const;
    void drawCursor(Adafruit_SSD1306& display) const;

    // logic functions
    void resetBoard();
    bool shouldMove(bool justPressed, bool pressed, uint8_t dir,
                    uint32_t delta_ms);
    void move();
};
