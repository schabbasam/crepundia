
#include "gfx.h"

#include <math.h>

namespace gfx {

void line(Adafruit_SSD1306& display, float x0, float y0, float x1, float y1,
          uint8_t thickness, float progress) {
    if (progress <= 0.0f || thickness == 0) return;
    // progress must be between 0 and 1
    if (progress > 1.0f) progress = 1.0f;

    // direction values
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float length = sqrtf(dx * dx + dy * dy);  // pythogoras

    // line can't be shorter than one pixel
    // also prevents division by 0
    if (length < 1.0f) return;

    // end values
    // they are not the same es x1 and y1 because of progress
    const float ex = x0 + dx * progress;
    const float ey = y0 + dy * progress;

    // unit vector perpendicular to the line
    // used to "fake" the thickness
    const float px = -dy / length;
    const float py = dx / length;

    // one line per thickness
    for (uint8_t i = 0; i < thickness; i++) {
        const int16_t offset = i - thickness / 2;

        display.drawLine((int16_t)roundf(x0 + px * offset),
                         (int16_t)roundf(y0 + py * offset),
                         (int16_t)roundf(ex + px * offset),
                         (int16_t)roundf(ey + py * offset), SSD1306_WHITE);
    }
}

void circle(Adafruit_SSD1306& display, int16_t cx, int16_t cy, int16_t radius,
            uint8_t thickness, float progress) {
    // same guards as in line
    if (progress <= 0.0f || radius <= 0 || thickness == 0) return;
    if (progress > 1.0f) progress = 1.0f;

    // one angle step moves about 1px along the circle
    const float step = 1.0f / radius;
    // this number is the approximation of 2 pi, basically 360°
    const float end_angle = 6.2831853f * progress;

    // same fake thickness with rings, each smaller than the previous
    for (uint8_t k = 0; k < thickness; k++) {
        const int16_t r = radius - k;
        if (r <= 0) break;

        // build the arc length
        for (float a = 0.0f; a <= end_angle; a += step) {
            // vertical and horizontal offsets calculated
            const int16_t x = cx + (int16_t)roundf(cosf(a) * r);
            const int16_t y = cy + (int16_t)roundf(sinf(a) * r);

            // unfortunately, i have to draw everything pixel by pixel
            display.drawPixel(x, y, SSD1306_WHITE);
        }
    }
}

// helper function to draw one pixel for the focus ring at a time
static void borderPixel(Adafruit_SSD1306& display, int16_t x, int16_t y,
                        uint16_t index, uint16_t offset) {
    // out of 4 pixel, 2 are turned on
    constexpr uint8_t PERIOD = 4;
    constexpr uint8_t ON = 2;

    // (index + offset) = pixel's position
    if ((index + offset) % PERIOD < ON) {
        display.drawPixel(x, y, SSD1306_WHITE);
    }
}

void focusRing(Adafruit_SSD1306& display, int16_t x, int16_t y, int16_t width,
               int16_t height, uint16_t offset) {
    if (width < 2 || height < 2) return;

    // starts at 0, but adds up across all 4 loops
    uint16_t index = 0;

    // black rectangle to make the gaps actually visible
    display.drawRect(x, y, width, height, SSD1306_BLACK);

    // the dashed border should rotate clock wise

    // top edge left to right
    for (int16_t i = 0; i < width; i++) {
        borderPixel(display, x + i, y, index++, offset);
    }

    // right edge top to bottom
    for (int16_t i = 1; i < height; i++) {
        borderPixel(display, x + width - 1, y + i, index++, offset);
    }

    // bottom edge right to left
    for (int16_t i = width - 2; i >= 0; i--) {
        borderPixel(display, x + i, y + height - 1, index++, offset);
    }

    // left edge bottom to top
    for (int16_t i = height - 2; i > 0; i--) {
        borderPixel(display, x, y + i, index++, offset);
    }
}

}  // namespace gfx
