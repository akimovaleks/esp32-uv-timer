#include "timer.h"
#include "relay.h"
#include <Arduino.h>

static portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;

static TimerState _state = TimerState::READY;
static ExposureSide _side = ExposureSide::BOTTOM;
static uint32_t _duration_ms = 0;
static uint32_t _start_ms = 0;

void Timer::init() {
    _state = TimerState::READY;
}

void Timer::start(ExposureSide side, uint32_t duration_sec) {
    portENTER_CRITICAL(&_mux);
    if (_state != TimerState::RUNNING) {
        _side = side;
        _duration_ms = duration_sec * 1000;
        _start_ms = millis();
        _state = TimerState::RUNNING;
        Relay::on();
    }
    portEXIT_CRITICAL(&_mux);
}

void Timer::stop() {
    portENTER_CRITICAL(&_mux);
    Relay::off();
    _state = TimerState::READY;
    portEXIT_CRITICAL(&_mux);
}

TimerStatus Timer::getStatus() {
    portENTER_CRITICAL(&_mux);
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
    portEXIT_CRITICAL(&_mux);
    return s;
}

void Timer::tick() {
    portENTER_CRITICAL(&_mux);
    if (_state == TimerState::RUNNING) {
        uint32_t elapsed = millis() - _start_ms;
        if (elapsed >= _duration_ms) {
            Relay::off();
            _state = TimerState::DONE;
        }
    }
    portEXIT_CRITICAL(&_mux);
}
