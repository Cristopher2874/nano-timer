#ifndef TIMER_H
#define TIMER_H

#include <cstdint>

struct TimerState {
    int total_seconds;
    int elapsed_seconds;
    bool is_paused;
    uint8_t current_mode; // 0 focus, 1 short break, 2 long break
};

void init_timer(TimerState& t, int seconds, uint8_t mode = 0);
void start_timer(TimerState& t);
void pause_timer(TimerState& t);
void update_timer(TimerState& t);
void reset_timer(TimerState& t);

#endif