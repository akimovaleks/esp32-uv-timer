#pragma once
#include <stdint.h>

enum class TimerState { READY, RUNNING, DONE };
enum class ExposureSide { BOTTOM, TOP };

struct TimerStatus {
    TimerState state;
    ExposureSide side;
    uint32_t remaining_ms;
    uint32_t duration_ms;
};

namespace Timer {
    void init();
    void start(ExposureSide side, uint32_t duration_sec);
    void stop();
    TimerStatus getStatus();
    void tick();
}
