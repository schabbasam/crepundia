
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Bounce2.h>
#include <Wire.h>

#include "config.h"
#include "shared/input.h"

InputManager input;

Bounce2::Button BUTTONS[BTN_COUNT];
Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, RESET_PIN);

void drawRect(int x, int y, bool pressed, int w = 20, int h = 20,
              int radius = 5) {
    if (pressed)
        display.fillRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    else
        display.drawRoundRect(x, y, w, h, radius, SSD1306_WHITE);
}

void drawButtonTest() {
    drawRect(33, 1, input.pressed(Button::UP));
    drawRect(33, 43, input.pressed(Button::DOWN));
    drawRect(12, 22, input.pressed(Button::LEFT));
    drawRect(54, 22, input.pressed(Button::RIGHT));

    drawRect(96, 1, input.pressed(Button::A));
    drawRect(96, 22, input.pressed(Button::B));
    drawRect(96, 43, input.pressed(Button::C));
}

constexpr float SQUARE_SIZE = 20.0f;
constexpr uint32_t FRAME_MS = 33;  // about 60 fps

// center the square at the start
float square_x = (WIDTH - SQUARE_SIZE) / 2.0f;
float square_y = (HEIGHT - SQUARE_SIZE) / 2.0f;

uint32_t last_move_ms = 0;
bool started = false;

float wrap(float value, float max) {
    // float modulo, result is in (-max, max)
    value = fmodf(value, max);
    // push negative results
    if (value < 0.0f) value += max;
    return value;
}

bool moveAndDrawSquare(uint8_t speed = 30) {
    uint32_t now = millis();

    // handling the startup differently
    // because delta can't be calculated with last_move_ms
    uint32_t delta;
    if (!started) {
        started = true;
        delta = FRAME_MS;
        last_move_ms = now;
    } else {
        delta = now - last_move_ms;
        // frame time limiter
        if (delta < FRAME_MS) return false;
        last_move_ms = now;
    }
    // clamp the delta to 100ms so the square doesn't jump around
    if (delta > 100) delta = 100;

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

    // ---- move ----
    float delta_sec = (float)delta / 1000.0f;
    square_x += mx * (float)speed * delta_sec;
    square_y += my * (float)speed * delta_sec;

    // wrap
    square_x = wrap(square_x, (float)WIDTH);
    square_y = wrap(square_y, (float)HEIGHT);

    // ---- draw ----
    // the values are only rounded to ints here

    int sx = (int)square_x;
    int sy = (int)square_y;
    int s = (int)SQUARE_SIZE;

    // the square itself
    display.fillRect(sx, sy, s, s, SSD1306_WHITE);

    // copies that appear on the exact opposite side of the screen
    if (sx + s > WIDTH) display.fillRect(sx - WIDTH, sy, s, s, SSD1306_WHITE);
    if (sy + s > HEIGHT) display.fillRect(sx, sy - HEIGHT, s, s, SSD1306_WHITE);

    // if square goes through the corner
    if (sx + s > WIDTH && sy + s > HEIGHT)
        display.fillRect(sx - WIDTH, sy - HEIGHT, s, s, SSD1306_WHITE);

    return true;
}

void setup() {
    input.begin();
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(1000000);  // 1 million Hz because why not
    // reset screen: true, automatically call Wire.begin: false (we just did)
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR, true, false)) {
        Serial.println("display did not start properly!");
        for (;;);
    }

    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        // pin reads HIGH when idle and LOW when pressed
        pinMode(BTN_PINS[i], INPUT_PULLUP);

        // Bounce2 filters false pressed (like a capacitor)
        BUTTONS[i].attach(BTN_PINS[i], INPUT_PULLUP);
        BUTTONS[i].interval(DEBOUNCE_MS);
        BUTTONS[i].setPressedState(LOW);
    }
}

void loop() {
    input.update();
    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        BUTTONS[i].update();
    }

    display.clearDisplay();
    // only display if square was moved
    if (moveAndDrawSquare(60)) {
        display.display();
    }
}
