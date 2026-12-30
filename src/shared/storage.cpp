
#include "storage.h"

#include <Preferences.h>

// NVS is the flash memory
static constexpr const char* NVS_NAMESPACE = "crepundia";

uint32_t loadHighScore(const char* game) {
    Preferences prefs;
    prefs.begin(NVS_NAMESPACE, true);  // true = read only

    // read the number under the key game
    // the fallback is 0
    uint32_t score = prefs.getUInt(game, 0);
    prefs.end();

    return score;
}

void saveHighScore(const char* game, uint32_t score) {
    Preferences prefs;
    prefs.begin(NVS_NAMESPACE, false);  // not read only this time

    prefs.putUInt(game, score);
    prefs.end();
}
