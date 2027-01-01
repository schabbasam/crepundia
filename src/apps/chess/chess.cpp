
#include "chess.h"

#include "pieces.h"

void Chess::enter() { resetBoard(); }

void Chess::draw(Adafruit_SSD1306& display) const { drawBoard(display); }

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
}

static void actuallyDrawIndicator(Adafruit_SSD1306& display, uint8_t row,
                                  uint8_t col, uint16_t color) {
    uint8_t x = col * 8;
    uint8_t y = row * 8;

    display.drawPixel(x + 6, y + 1, color);
    display.drawPixel(x + 7, y + 1, color);
    display.drawPixel(x + 7, y + 2, color);
}

void Chess::drawIndicator(Adafruit_SSD1306& display, uint8_t square) const {
    uint8_t row = square / 8;
    uint8_t col = square % 8;
    bool is_black = (row + col) % 2 != 0;

    if (!is_black) return;

    if (board[square] > 0) {
        actuallyDrawIndicator(display, row, col, SSD1306_BLACK);
    } else {
        actuallyDrawIndicator(display, row, col, SSD1306_WHITE);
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

void Chess::update(const InputManager& input, uint32_t delta_ms) {}
