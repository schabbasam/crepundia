
#pragma once

#include <Adafruit_SSD1306.h>

// gfx will contain useful functions to draw stuff on the screen.
// this way the apps will stay cleaner and i will reduce duplicate code
namespace gfx {

// floats because they will be multiplyed with progress
void line(Adafruit_SSD1306& display, float x0, float y0, float x1, float y1,
          uint8_t thickness, float progress);

// int16_t instead of uint8_t because values might not be on screen
void circle(Adafruit_SSD1306& display, int16_t cx, int16_t cy, int16_t radius,
            uint8_t thickness, float progress);

// draw a dashed rectangle around a box
// offset moves the dashes around the border
void focusRing(Adafruit_SSD1306& display, int16_t x, int16_t y, int16_t width,
               int16_t height, uint16_t offset);

}  // namespace gfx
