#include "relay.h"
#include <Arduino.h>

static const uint8_t RELAY_PIN = 16;
static bool _state = false;

void Relay::init() {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    _state = false;
}

void Relay::on() {
    digitalWrite(RELAY_PIN, HIGH);
    _state = true;
}

void Relay::off() {
    digitalWrite(RELAY_PIN, LOW);
    _state = false;
}

bool Relay::isOn() {
    return _state;
}
