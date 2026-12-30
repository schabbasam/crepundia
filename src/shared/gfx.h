
#pragma once

#include <Adafruit_SSD1306.h>

// gfx will contain useful functions to draw stuff on the screen.
// this way the apps will stay cleaner and i will reduce duplicate code
namespace gfx {

// floats because they will be multiplyed with progress
void line(Adafruit_SSD1306& display, float x0, float y0, float x1, float y1,
          uint8_t thickness, float progress);

void circle(Adafruit_SSD1306& display, uint8_t cx, uint8_t cy, uint8_t radius,
            uint8_t thickness, float progress);

// draw a dashed rectangle around a box
// offset moves the dashes around the border
void focusRing(Adafruit_SSD1306& display, uint8_t x, uint8_t y, uint8_t width,
               uint8_t height, uint8_t offset);

}  // namespace gfx
