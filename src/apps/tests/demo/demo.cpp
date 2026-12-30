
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
