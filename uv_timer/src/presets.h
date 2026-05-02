#pragma once
#include <stdint.h>

struct Preset {
    char name[64];
    uint8_t bottom_sec;
    uint8_t top_sec;
};

static const uint8_t PRESET_COUNT = 5;

namespace Presets {
    void init();
    Preset get(uint8_t index);
    void save(uint8_t index, const Preset& p);
    void resetToDefaults();
}
