
#include "chess.h"

#include "pieces.h"

void Chess::enter() {}

void Chess::draw(Adafruit_SSD1306& display) const {
    drawBoard(display);
    drawPiece(display, 3, -2);
    drawPiece(display, 4, 2);
}

void Chess::drawBoard(Adafruit_SSD1306& display) const {
    for (uint8_t r = 8; r < 64; r += 8)
        display.drawLine(r, 1, r, 63, SSD1306_WHITE);

    for (uint8_t c = 8; c < 64; c += 8)
        display.drawLine(1, c, 63, c, SSD1306_WHITE);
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
        display.fillRect(x, y, 8, 8, SSD1306_WHITE);
        display.drawBitmap(x, y, PIECE_BITMAPS[abs(piece)], 8, 8,
                           SSD1306_BLACK);
    }
}

void Chess::update(const InputManager& input, uint32_t delta_ms) {}
