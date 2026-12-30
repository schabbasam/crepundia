
#pragma once

#include <stdint.h>  // for uint32_t

// for storage, the Preferences library will be used.
// it uses the esp32's flash memory and comes with the core library

// pretty much the only thing i will save is the high score

// return 0 if nothing is saved yet
uint32_t loadHighScore(const char* game);

// save a new highscore, only if it is the new best
void saveHighScore(const char* game, uint32_t score);
