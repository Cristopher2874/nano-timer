#include "config.h"
#include <fstream>
#include <string>

namespace {

int normalize_minutes(int value, int fallback) {
    return value > 0 ? value : fallback;
}

bool load_from_file(const char* path, int &focus, int &short_b, int &long_b) {
    std::ifstream file(path);

    if (!file) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        const std::string key = line.substr(0, separator);
        const std::string value = line.substr(separator + 1);

        try {
            if (key == "focus") {
                focus = std::stoi(value);
            } else if (key == "short") {
                short_b = std::stoi(value);
            } else if (key == "long") {
                long_b = std::stoi(value);
            }
        } catch (...) {
        }
    }

    return true;
}

}

void load_config(int &focus, int &short_b, int &long_b) {
    int default_focus = normalize_minutes(focus, 25);
    int default_short = normalize_minutes(short_b, 5);
    int default_long = normalize_minutes(long_b, 15);

    focus = default_focus;
    short_b = default_short;
    long_b = default_long;

    if (!load_from_file("config.ini", focus, short_b, long_b)) {
        load_from_file("confg.ini", focus, short_b, long_b);
    }

    focus = normalize_minutes(focus, default_focus);
    short_b = normalize_minutes(short_b, default_short);
    long_b = normalize_minutes(long_b, default_long);
}

void save_config(int focus, int short_b, int long_b) {
    std::ofstream file("config.ini", std::ios::trunc);

    if (!file) {
        return;
    }

    file << "focus=" << normalize_minutes(focus, 25) << '\n';
    file << "short=" << normalize_minutes(short_b, 5) << '\n';
    file << "long=" << normalize_minutes(long_b, 15) << '\n';
}