
#include "movesquare.h"

#include "config.h"

void MoveSquare::enter() {
    square_x = (WIDTH - SQUARE_SIZE) / 2.0f;
    square_y = (HEIGHT - SQUARE_SIZE) / 2.0f;
}

static float wrap(float value, float max) {
    // float modulo, result is in (-max, max)
    value = fmodf(value, max);
    // push negative results
    if (value < 0.0f) value += max;
    return value;
}

void MoveSquare::update(const InputManager& input, uint32_t delta_ms) {
    // clamp the delta to 100ms so the square doesn't jump around
    if (delta_ms > 100) delta_ms = 100;

    // ---- input ----
    float mx = 0.0f;
    float my = 0.0f;

    // left + right or up + down cancel each other
    if (input.pressed(Button::UP)) my -= 1.0f;
    if (input.pressed(Button::DOWN)) my += 1.0f;
    if (input.pressed(Button::LEFT)) mx -= 1.0f;
    if (input.pressed(Button::RIGHT)) mx += 1.0f;

    // normalize diagonal
    if (mx != 0.0f && my != 0.0f) {
        constexpr float SQUARE_ROOT_OF_2 = 0.70710678f;
        mx *= SQUARE_ROOT_OF_2;
        my *= SQUARE_ROOT_OF_2;
    }

    // ---- movement ----
    float delta_sec = delta_ms / 1000.0f;
    square_x += mx * SPEED * delta_sec;
    square_y += my * SPEED * delta_sec;

    // wrap
    square_x = wrap(square_x, WIDTH);
    square_y = wrap(square_y, HEIGHT);
}

void MoveSquare::draw(Adafruit_SSD1306& display) const {
    // the values are only rounded to ints here
    int sx = static_cast<int>(square_x);
    int sy = static_cast<int>(square_y);
    int s = static_cast<int>(SQUARE_SIZE);

    // the square itself
    display.fillRect(sx, sy, s, s, SSD1306_WHITE);

    // copies that appear on the exact opposite side of the screen
    if (sx + s > WIDTH) display.fillRect(sx - WIDTH, sy, s, s, SSD1306_WHITE);
    if (sy + s > HEIGHT) display.fillRect(sx, sy - HEIGHT, s, s, SSD1306_WHITE);

    // if square goes through the corner
    if (sx + s > WIDTH && sy + s > HEIGHT)
        display.fillRect(sx - WIDTH, sy - HEIGHT, s, s, SSD1306_WHITE);
}
