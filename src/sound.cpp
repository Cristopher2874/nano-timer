#include "sound.h"

#ifdef _WIN32
#include <windows.h>

void beep_start() {
    // Confirmation tone for a manual start.
    MessageBeep(MB_ICONASTERISK);
    Beep(900, 140);
}

void beep_end() {
    // High-attention sequence for phase transitions.
    MessageBeep(MB_ICONEXCLAMATION);
    Sleep(50);

    Beep(1400, 220);
    Sleep(40);
    Beep(1100, 220);
    Sleep(40);
    Beep(1600, 260);
    Sleep(60);
    Beep(1200, 220);
    Sleep(40);
    Beep(1800, 320);

    MessageBeep(MB_ICONHAND);
}

#else
#include <iostream>
#include <thread>
#include <chrono>

void beep_start() {
    std::cout << "\a";
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "\a";
    std::cout.flush();
}

void beep_end() {
    std::cout << "\a";
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(120));
    std::cout << "\a";
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(120));
    std::cout << "\a";
    std::cout.flush();
}

#endif