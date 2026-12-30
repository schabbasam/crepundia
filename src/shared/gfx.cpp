
#include "gfx.h"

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
                         (int16_t)roundf(x1 + ex * offset),
                         (int16_t)roundf(y1 + ey * offset), SSD1306_WHITE);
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

        for (float a = 0.0f; a <= end_angle; a += step) {
            // vertical and horizontal offsets calculated
            const int16_t x = cx + (int16_t)roundf(cosf(a) * r);
            const int16_t y = cy + (int16_t)roundf(sinf(a) * r);

            display.drawPixel(x, y, SSD1306_WHITE);
        }
    }
}
}  // namespace gfx
