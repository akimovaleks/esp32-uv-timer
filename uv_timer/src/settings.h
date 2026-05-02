#pragma once
#include <stdint.h>

namespace Settings {
    void init();
    uint8_t getRelayPin();
    void setRelayPin(uint8_t pin);
}
