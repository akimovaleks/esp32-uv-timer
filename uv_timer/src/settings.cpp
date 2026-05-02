#include "settings.h"
#include <Preferences.h>

static Preferences _prefs;
static uint8_t _relayPin = 16;

void Settings::init() {
    _prefs.begin("settings", false);
    _relayPin = _prefs.getUChar("relay_pin", 16);
}

uint8_t Settings::getRelayPin() {
    return _relayPin;
}

void Settings::setRelayPin(uint8_t pin) {
    _relayPin = pin;
    _prefs.putUChar("relay_pin", pin);
}
