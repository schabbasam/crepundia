
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Wire.h>

// ---- constants and pins ----
enum Button { UP, DOWN, LEFT, RIGHT, A, B, C, BTN_COUNT };
const uint8_t BTN_PINS[BTN_COUNT] = {25, 13, 17, 12, 32, 15, 27};

// screen
const uint8_t WIDTH = 128;
const uint8_t HEIGHT = 64;
const uint8_t SDA_PIN = 0;
const uint8_t SCL_PIN = 4;
// -1 = no reset pin
Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, -1);

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
    // reset screen: true, automatically call Wire.begin: false (we just did)
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false)) {
        Serial.println("display did not start properly!");
        for (;;);
    }
}

void loop() {
    Serial.println("just a test");
    delay(1000);
}
