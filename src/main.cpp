
#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    Serial.println("---- started serial ----");
}

void loop() {
    Serial.println("just a test");
    delay(1000);
}
