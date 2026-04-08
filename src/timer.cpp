#include "timer.h"
#include <chrono>

static std::chrono::steady_clock::time_point last_tick;
static bool has_last_tick = false;

void init_timer(TimerState& t, int seconds, uint8_t mode) {
    t.total_seconds = seconds > 0 ? seconds : 1;
    t.elapsed_seconds = 0;
    t.is_paused = true;
    t.current_mode = mode;
    has_last_tick = false;
    last_tick = std::chrono::steady_clock::now();
}

void start_timer(TimerState& t) {
    if (!t.is_paused) {
        return;
    }

    t.is_paused = false;
    has_last_tick = true;
    last_tick = std::chrono::steady_clock::now();
}

void pause_timer(TimerState& t) {
    if (t.is_paused) {
        return;
    }

    update_timer(t);
    t.is_paused = true;
    has_last_tick = false;
}

void update_timer(TimerState& t) {
    if (t.is_paused) return;

    auto now = std::chrono::steady_clock::now();
    if (!has_last_tick) {
        last_tick = now;
        has_last_tick = true;
        return;
    }

    auto diff = std::chrono::duration_cast<std::chrono::seconds>(now - last_tick);

    if (diff.count() >= 1) {
        t.elapsed_seconds += static_cast<int>(diff.count());
        last_tick += std::chrono::seconds(diff.count());

        if (t.elapsed_seconds > t.total_seconds) {
            t.elapsed_seconds = t.total_seconds;
        }
    }
}

void reset_timer(TimerState& t) {
    t.elapsed_seconds = 0;
    t.is_paused = true;
    has_last_tick = false;
    last_tick = std::chrono::steady_clock::now();
}