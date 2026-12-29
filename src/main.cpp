
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Bounce2.h>
#include <Wire.h>

#include "config.h"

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
    drawRect(33, 1, BUTTONS[UP].isPressed());
    drawRect(12, 22, BUTTONS[LEFT].isPressed());
    drawRect(54, 22, BUTTONS[RIGHT].isPressed());
    drawRect(33, 43, BUTTONS[DOWN].isPressed());

    drawRect(96, 1, BUTTONS[A].isPressed());
    drawRect(96, 22, BUTTONS[B].isPressed());
    drawRect(96, 43, BUTTONS[C].isPressed());
}

constexpr float SQUARE_SIZE = 20.0f;
constexpr uint32_t FRAME_MS = 33;
float square_x = (WIDTH - SQUARE_SIZE) / 2.0f;
float square_y = (HEIGHT - SQUARE_SIZE) / 2.0f;

uint32_t last_ms = 0;
uint32_t next_frame = 0;

void moveAndDrawSquare(uint8_t speed = 1, uint8_t size = 20) {
    uint32_t now = millis();
    uint32_t delta = (uint32_t)(now - last_ms);
    last_ms = now;
    if (delta > 100) delta = 100;

    if ((uint32_t)(now - next_frame) < FRAME_MS) {
        return;
    }
    next_frame = now + FRAME_MS;

    // ---- input ----
    int8_t movement_x = 0;
    int8_t movement_y = 0;

    if (BUTTONS[UP].isPressed()) {
        movement_y = -1;
    } else if (BUTTONS[DOWN].isPressed()) {
        movement_y = 1;
    } else {
        movement_y = 0;
    }

    if (BUTTONS[LEFT].isPressed()) {
        movement_x = -1;
    } else if (BUTTONS[RIGHT].isPressed()) {
        movement_x = 1;
    } else {
        movement_x = 0;
    }

    // ---- vector + normalize ----
    float mx = (float)movement_x;
    float my = (float)movement_y;

    if (mx != 0.0f && my != 0.0f) {
    }

    // ---- move ----
    float delta_sec = delta / 1000.0f;
    square_x += mx * speed * delta_sec;
    square_y += my * speed * delta_sec;

    // somehow scroll through the border and come out from the other side

    display.fillRect((int)square_x, (int)square_y, (int)SQUARE_SIZE,
                     (int)SQUARE_SIZE, SSD1306_WHITE);
}

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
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
    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        BUTTONS[i].update();
    }

    display.clearDisplay();
    drawButtonTest();
    display.display();
}
