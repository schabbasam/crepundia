#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Wire.h>

#include "apps/chess/chess.h"
#include "apps/home/home.h"
#include "apps/menu/menu.h"
#include "apps/tests/buttontest/buttontest.h"
#include "apps/tests/demo/demo.h"
#include "apps/tests/movesquare/movesquare.h"
#include "apps/tetris/tetris.h"
#include "apps/tictactoe/tictactoe.h"
#include "config.h"
#include "shared/appmanager.h"
#include "shared/input.h"

InputManager input;
Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, RESET_PIN);

AppManager manager;

// all apps
Home home;
ButtonTest button_test;
MoveSquare move_square;
Demo demo;
TicTacToe tictactoe;
Tetris tetris;
Chess chess;

Menu menu(manager, home, button_test, move_square, demo, tictactoe, tetris,
          chess);

uint32_t last_ms = 0;

void setup() {
    Serial.begin(115200);
    input.begin();

    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(1000000);  // 1 million Hz because why not

    // reset screen: true, automatically call Wire.begin: false (we just did)
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR, true, false)) {
        Serial.println("display did not start properly!");
        for (;;);
    }

    // menu is the first screen after boot and the back target
    manager.setMenu(&menu);
    manager.switchTo(&menu);
}

void loop() {
    // clock used by some apps
    uint32_t now = millis();
    uint32_t delta_ms = now - last_ms;
    last_ms = now;

    input.update();

    display.clearDisplay();

    manager.update(input, delta_ms);
    manager.draw(display);

    display.display();
}
