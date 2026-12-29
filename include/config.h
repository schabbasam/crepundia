// pragma once prevents this file from being importet multiple times
#pragma once
// this import is needed for uint8_t
#include <Arduino.h>

// constexpr means the compiler knows the value already at compile time

// ---- buttons ----
enum Button { UP, DOWN, LEFT, RIGHT, A, B, C, BTN_COUNT };
constexpr uint8_t BTN_PINS[BTN_COUNT] = {25, 13, 17, 12, 32, 15, 27};
constexpr uint8_t DEBOUNCE_MS = 25;

// ---- screen ----
constexpr uint8_t WIDTH = 128;
constexpr uint8_t HEIGHT = 64;
constexpr uint8_t SDA_PIN = 0;
constexpr uint8_t SCL_PIN = 4;
constexpr uint8_t RESET_PIN = -1;  // -1 = no pin
constexpr uint8_t SCREEN_ADDR = 0x3C;
