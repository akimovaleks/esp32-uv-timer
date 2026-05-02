#include "relay.h"
#include "settings.h"
#include <Arduino.h>

static const uint8_t LED_PIN = 2;  // встроенный светодиод ESP32-DevKit

static uint8_t _pin = 16;
static bool _state = false;

void Relay::init() {
    _pin = Settings::getRelayPin();
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    _state = false;
}

void Relay::on() {
    digitalWrite(_pin, HIGH);
    digitalWrite(LED_PIN, HIGH);
    _state = true;
}

void Relay::off() {
    digitalWrite(_pin, LOW);
    digitalWrite(LED_PIN, LOW);
    _state = false;
}

bool Relay::isOn() {
    return _state;
}

uint8_t Relay::getPin() {
    return _pin;
}

void Relay::setPin(uint8_t pin) {
    off();
    pinMode(_pin, INPUT);       // освобождаем старый пин
    Settings::setRelayPin(pin);
    _pin = pin;
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
    _state = false;
}
