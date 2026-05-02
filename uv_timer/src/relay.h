#pragma once

namespace Relay {
    void init();   // GPIO16 → LOW, pinMode OUTPUT
    void on();
    void off();
    bool isOn();
}
