
#include "chess.h"

#include "pieces.h"
#include "shared/gfx.h"

void Chess::enter() { reset(); }

void Chess::reset() {
    // always start cursor at white king
    cursor = 60;
    selected = -1;
    ring_ms = 0;
    resetBoard();
}

void Chess::draw(Adafruit_SSD1306& display) const {
    drawBoard(display);
    drawCursor(display);
}

void Chess::drawCursor(Adafruit_SSD1306& display) const {
    gfx::focusRing(display, coordX(cursor), coordY(cursor), 9, 9,
                   0 - ring_ms / 50);

    if (selected < 0) return;
    gfx::focusRing(display, coordX(selected), coordY(selected), 9, 9,
                   0 - ring_ms / 50);
}

void Chess::drawBoard(Adafruit_SSD1306& display) const {
    // 7 lines each, no frame because it can't fit
    for (uint8_t i = 1; i < 8; i++) {
        display.drawLine(coord(i), 1, coord(i), 63, SSD1306_WHITE);
        display.drawLine(1, coord(i), 63, coord(i), SSD1306_WHITE);
    }

    for (uint8_t s = 0; s < 64; s++) {
        drawPiece(display, s, board[s]);
        drawIndicator(display, s);
    };

    // borders left and right
    display.drawLine(0, 1, 0, 63, SSD1306_WHITE);
    display.drawLine(64, 1, 64, 63, SSD1306_WHITE);
}

void Chess::drawIndicator(Adafruit_SSD1306& display, uint8_t square) const {
    // field has to be empty
    if (board[square] != 0) return;

    uint8_t row = square / 8;
    uint8_t col = square % 8;
    bool is_black = (row + col) % 2 != 0;

    if (is_black)
        display.drawBitmap(col * 8, row * 8, EMPTY_BLACK, 8, 8, SSD1306_WHITE);
}

void Chess::drawPiece(Adafruit_SSD1306& display, uint8_t square,
                      int8_t piece) const {
    if (piece == 0) return;

    const uint8_t x = (square % 8) * 8;
    const uint8_t y = (square / 8) * 8;

    if (piece < 0) {
        display.drawBitmap(x, y, PIECE_BITMAPS[abs(piece)], 8, 8,
                           SSD1306_WHITE);
    } else {
        display.fillRect(x + 1, y + 1, 7, 7, SSD1306_WHITE);
        display.drawBitmap(x, y, PIECE_BITMAPS[abs(piece)], 8, 8,
                           SSD1306_BLACK);
    }
}

void Chess::resetBoard() {
    for (uint8_t s = 0; s < 64; s++) board[s] = Empty;

    for (uint8_t col = 0; col < 8; col++) {
        board[col] = BACK_ROW[col];
        board[col + 8] = Pawn;
        board[col + 56] = -BACK_ROW[col];
        board[col + 48] = -Pawn;
    }
}

bool Chess::shouldMove(bool justPressed, bool pressed, uint8_t dir,
                       uint32_t delta_ms) {
    constexpr uint16_t INIT_DELAY = 300;
    constexpr uint16_t REPEAT_INTERVAL = 70;

    // immediatly move, no repeat yet
    if (justPressed) {
        move_ms[dir] = 0;
        repeating[dir] = false;
        return true;
    }

    // reset and don't move
    if (!pressed) {
        move_ms[dir] = 0;
        repeating[dir] = false;
        return false;
    }

    // if it is pressed
    move_ms[dir] += delta_ms;

    uint16_t treshhold = repeating[dir] ? REPEAT_INTERVAL : INIT_DELAY;

    // after a certain treshhold, repeat and move
    if (move_ms[dir] >= treshhold) {
        move_ms[dir] -= treshhold;
        repeating[dir] = true;
        return true;
    }

    // if pressed but didn't surpass treshhold
    return false;
}

void Chess::update(const InputManager& input, uint32_t delta_ms) {
    ring_ms += delta_ms;

    // cursor movement, wraps if out of bounds and hold to repeat
    if (shouldMove(input.justPressed(Button::UP), input.pressed(Button::UP), UP,
                   delta_ms))
        cursor = (cursor < 8) ? cursor + 56 : cursor - 8;

    if (shouldMove(input.justPressed(Button::DOWN), input.pressed(Button::DOWN),
                   DOWN, delta_ms))
        cursor = (cursor >= 56) ? cursor - 56 : cursor + 8;

    if (shouldMove(input.justPressed(Button::LEFT), input.pressed(Button::LEFT),
                   LEFT, delta_ms))
        cursor = (cursor % 8 == 0) ? cursor + 7 : cursor - 1;

    if (shouldMove(input.justPressed(Button::RIGHT),
                   input.pressed(Button::RIGHT), RIGHT, delta_ms))
        cursor = (cursor % 8 == 7) ? cursor - 7 : cursor + 1;

    // select with A or C
    if (input.justPressed(Button::A) || input.justPressed(Button::C)) {
        // select if nothing selected, else move
        if (selected < 0) {
            selected = cursor;
        } else {
            move();
        }
    }

    // cancel select with B
    if (input.justPressed(Button::B)) selected = -1;
}

void Chess::move() {}
