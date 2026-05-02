#include <Arduino.h>
#include "relay.h"
#include "timer.h"
#include "presets.h"

void setup() {
    Relay::init();
    Timer::init();
    Presets::init();
    Serial.begin(115200);
    Serial.println("UV Timer booting...");
}

void loop() {
    Timer::tick();
}
