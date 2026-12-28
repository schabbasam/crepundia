
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Bounce2.h>
#include <Wire.h>

// ---- constants and pins ----
enum Button { UP, DOWN, LEFT, RIGHT, A, B, C, BTN_COUNT };
const uint8_t BTN_PINS[BTN_COUNT] = {25, 13, 17, 12, 32, 15, 27};
Bounce2::Button BUTTONS[BTN_COUNT];

// screen
const uint8_t WIDTH = 128;
const uint8_t HEIGHT = 64;
const uint8_t SDA_PIN = 0;
const uint8_t SCL_PIN = 4;
// -1 = no reset pin
Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, -1);

void drawRect(int x, int y, bool pressed, int w = 20, int h = 20,
              int radius = 5) {
    if (pressed)
        display.fillRoundRect(x, y, w, h, radius, SSD1306_WHITE);
    else
        display.drawRoundRect(x, y, w, h, radius, SSD1306_WHITE);
}

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
    // reset screen: true, automatically call Wire.begin: false (we just did)
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false)) {
        Serial.println("display did not start properly!");
        for (;;);
    }

    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        // pin reads HIGH when idle and LOW when pressed
        pinMode(BTN_PINS[i], INPUT_PULLUP);

        // Bounce2 filters false pressed (like a capacitor)
        BUTTONS[i].attach(BTN_PINS[i], INPUT_PULLUP);
        BUTTONS[i].interval(25);  // debounce interval 25ms
        BUTTONS[i].setPressedState(LOW);
    }
}

void loop() {
    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        BUTTONS[i].update();
        if (BUTTONS[i].pressed()) {
            Serial.printf("button %u pressed\n", i);
        }
    }

    display.clearDisplay();

    drawRect(33, 1, BUTTONS[UP].isPressed());
    drawRect(12, 22, BUTTONS[LEFT].isPressed());
    drawRect(54, 22, BUTTONS[RIGHT].isPressed());
    drawRect(33, 43, BUTTONS[DOWN].isPressed());

    drawRect(96, 1, BUTTONS[A].isPressed());
    drawRect(96, 22, BUTTONS[B].isPressed());
    drawRect(96, 43, BUTTONS[C].isPressed());

    display.display();
}
