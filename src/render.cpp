#include "render.h"
#include <cstdio>
#include <algorithm>

void render(const TimerState& t) {
    static int last_seconds = -1;
    const char* mode_str[] = {"FOCUS", "SHORT", "LONG"};

    if (t.total_seconds <= 0) {
        return;
    }

    int remaining = std::max(0, t.total_seconds - t.elapsed_seconds);
    if (remaining == last_seconds) return;

    last_seconds = remaining;

    int minutes = remaining / 60;
    int seconds = remaining % 60;

    int bar_width = 20;
    float progress = static_cast<float>(std::min(t.elapsed_seconds, t.total_seconds)) / static_cast<float>(t.total_seconds);
    int pos = (int)(bar_width * progress);

    std::printf("\r%s %02d:%02d [", mode_str[t.current_mode], minutes, seconds);

    for (int i = 0; i < bar_width; i++) {
        if (i < pos) std::printf("#");
        else std::printf("-");
    }

    std::printf("]");
    std::fflush(stdout);
}