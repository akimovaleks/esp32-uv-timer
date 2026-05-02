#include "timer.h"
#include "relay.h"
#include <Arduino.h>

static TimerState _state = TimerState::READY;
static ExposureSide _side = ExposureSide::BOTTOM;
static uint32_t _duration_ms = 0;
static uint32_t _start_ms = 0;

void Timer::init() {
    _state = TimerState::READY;
}

void Timer::start(ExposureSide side, uint32_t duration_sec) {
    if (_state == TimerState::RUNNING) return;
    _side = side;
    _duration_ms = duration_sec * 1000;
    _start_ms = millis();
    _state = TimerState::RUNNING;
    Relay::on();
}

void Timer::stop() {
    Relay::off();
    _state = TimerState::READY;
}

TimerStatus Timer::getStatus() {
    TimerStatus s;
    s.state = _state;
    s.side = _side;
    s.duration_ms = _duration_ms;
    if (_state == TimerState::RUNNING) {
        uint32_t elapsed = millis() - _start_ms;
        s.remaining_ms = (_duration_ms > elapsed) ? (_duration_ms - elapsed) : 0;
    } else {
        s.remaining_ms = 0;
    }
    return s;
}

void Timer::tick() {
    if (_state != TimerState::RUNNING) return;
    uint32_t elapsed = millis() - _start_ms;
    if (elapsed >= _duration_ms) {
        Relay::off();
        _state = TimerState::DONE;
    }
}
