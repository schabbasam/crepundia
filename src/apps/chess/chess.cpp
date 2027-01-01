
#include "chess.h"

void Chess::enter() {}

void Chess::draw(Adafruit_SSD1306& display) const { drawBoard(display); }

void Chess::drawBoard(Adafruit_SSD1306& display) const {
    for (uint8_t r = 8; r < 64; r += 8)
        display.drawLine(r, 1, r, 63, SSD1306_WHITE);

    for (uint8_t c = 8; c < 64; c += 8)
        display.drawLine(1, c, 63, c, SSD1306_WHITE);
}

void Chess::drawPiece(Adafruit_SSD1306& display) const {}

void Chess::update(const InputManager& input, uint32_t delta_ms) {}
