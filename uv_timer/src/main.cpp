#include <Arduino.h>
#include "relay.h"
#include "timer.h"
#include "presets.h"
#include "wifi_setup.h"
#include "web_server.h"

void setup() {
    Relay::init();
    Timer::init();
    Presets::init();
    Serial.begin(115200);
    Serial.println("UV Timer booting...");
    WiFiSetup::init();
    WebServer::init();
}

void loop() {
    Timer::tick();
    WiFiSetup::loop();
}
