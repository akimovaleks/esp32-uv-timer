#pragma once
#include <stdint.h>

namespace Relay {
    void init();
    void on();
    void off();
    bool isOn();
    uint8_t getPin();
    void setPin(uint8_t pin);  // меняет пин, выключает реле, сохраняет в NVS
}
