#include <Arduino.h>
#include "relay.h"

void setup() {
    Relay::init();  // ПЕРВЫМ — до всего остального
    Serial.begin(115200);
    Serial.println("UV Timer booting...");
}

void loop() {
}
