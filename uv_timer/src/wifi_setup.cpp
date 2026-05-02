#include "wifi_setup.h"
#include <WiFiManager.h>
#include <ESPmDNS.h>

static WiFiManager _wm;

void WiFiSetup::init() {
    _wm.setConfigPortalTimeout(180);
    _wm.autoConnect("UVBox-Setup");

    if (MDNS.begin("uvbox")) {
        MDNS.addService("http", "tcp", 80);
    }
}

void WiFiSetup::loop() {
}
