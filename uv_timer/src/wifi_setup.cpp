#include "wifi_setup.h"
#include <WiFiManager.h>
#include <ESPmDNS.h>

static WiFiManager _wm;

void WiFiSetup::init() {
    _wm.setConfigPortalTimeout(180);
    bool connected = _wm.autoConnect("UVBox-Setup");

    if (!connected) {
        Serial.println("[WiFi] No connection after timeout, running offline");
    } else {
        Serial.println("[WiFi] Connected");
        if (MDNS.begin("uvbox")) {
            MDNS.addService("http", "tcp", 80);
            Serial.println("[WiFi] mDNS: http://uvbox.local");
        }
    }
}

void WiFiSetup::loop() {
}
