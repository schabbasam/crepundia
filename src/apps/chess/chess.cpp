
#include "chess.h"

#include "pieces.h"

void Chess::enter() {}

void Chess::draw(Adafruit_SSD1306& display) const {
    drawBoard(display);
    drawPiece(display, 3, -2);
    drawPiece(display, 4, 2);
}

void Chess::drawBoard(Adafruit_SSD1306& display) const {
    // 7 lines each, no frame because it can't fit
    for (uint8_t i = 1; i < 8; i++) {
        display.drawLine(coord(i), 0, coord(i), 63, SSD1306_WHITE);
        display.drawLine(0, coord(i), 63, coord(i), SSD1306_WHITE);
    }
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
