#include "presets.h"
#include <Preferences.h>
#include <string.h>

static Preferences _prefs;

static const Preset DEFAULTS[PRESET_COUNT] = {
    {"Штамп тонкий 2мм",  8,  25},
    {"Штамп средний 3мм", 12, 35},
    {"Штамп толстый 4мм", 18, 45},
    {"Печать круглая",    10, 30},
    {"Тестовый",           5,  5},
};

void Presets::init() {
    _prefs.begin("presets", false);
    if (!_prefs.isKey("init")) {
        resetToDefaults();
        _prefs.putBool("init", true);
    }
}

Preset Presets::get(uint8_t index) {
    if (index >= PRESET_COUNT) return DEFAULTS[0];
    Preset p = DEFAULTS[index];
    char key[8];
    snprintf(key, sizeof(key), "p%d", index);
    _prefs.getBytes(key, &p, sizeof(Preset));
    return p;
}

void Presets::save(uint8_t index, const Preset& p) {
    if (index >= PRESET_COUNT) return;
    char key[8];
    snprintf(key, sizeof(key), "p%d", index);
    _prefs.putBytes(key, &p, sizeof(Preset));
}

void Presets::resetToDefaults() {
    for (uint8_t i = 0; i < PRESET_COUNT; i++) {
        save(i, DEFAULTS[i]);
    }
}
