
#include "demo.h"

#include "config.h"
#include "shared/gfx.h"
#include "shared/storage.h"

void Demo::enter() {
    best = loadHighScore("demo");
    score = 0;
    page = 0;
}

void Demo::update(const InputManager& input, uint32_t delta_ms) {
    // left/right switches the page
    if (input.justPressed(Button::LEFT) || input.justPressed(Button::RIGHT)) {
        // since there are only two pages, it doesn't matter which direction
        page = (page + 1) % 2;
    }

    // ---- timers ----
    // full line in half 2 seconds
    progress += delta_ms / 1000.0f * 0.5f;
    // short pause before repeating
    if (progress > 1.2f) progress = 0.0f;
    ring_ms += delta_ms;

    // ---- storage input ----
    // increment on A
    if (page == 1 && input.justPressed(Button::A)) {
        score++;
        if (score > best) {
            best = score;
            saveHighScore("demo", best);
        }
    }

    // reset on B
    if (page == 1 && input.justPressed(Button::B)) {
        score = 0;
    }
}

void Demo::draw(Adafruit_SSD1306& display) const {
    if (page == 0) {
        // two lines, one is thicker
        gfx::line(display, 4, 4, WIDTH - 5, 4, 1, progress);
        gfx::line(display, 4, 8, WIDTH - 5, 8, 2, progress);

        // thick diagonal
        gfx::line(display, 6, 58, 40, 20, 3, progress);

        // circle
        gfx::circle(display, 96, 30, 16, 2, progress);

        // dashed rect, 1px per 50ms
        gfx::focusRing(display, 50, 48, 26, 12, (uint16_t)(0 - ring_ms / 50));
    } else {
        // a little text
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);

        display.print("score: ");
        display.println(score);

        display.print("best: ");
        display.println(best);

        display.println();
        display.print("A: +1 | B: reset");
    }
}
