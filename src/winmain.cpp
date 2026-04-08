#include <windows.h>
#include "timer.h"
#include "sound.h"
#include "config.h"

#include <algorithm>

#define ID_START 1
#define ID_PAUSE 2
#define ID_RESET 3
#define ID_RESUME 7
#define ID_FOCUS 4
#define ID_SHORT 5
#define ID_LONG 6

namespace {

constexpr int kClientWidth = 360;
constexpr int kClientHeight = 240;
constexpr UINT kRefreshTimerId = 1;
constexpr UINT kRefreshIntervalMs = 250;

TimerState timer{};
HWND hFocus = nullptr;
HWND hShort = nullptr;
HWND hLong = nullptr;

int focus_minutes = 25;
int short_minutes = 5;
int long_minutes = 15;
int cycle_count = 0;

int get_input_value(HWND hEdit)
{
    wchar_t buffer[16] = {};
    GetWindowTextW(hEdit, buffer, 16);
    int value = _wtoi(buffer);
    return value > 0 ? value : 0;
}

void set_input_value(HWND hEdit, int value)
{
    wchar_t buffer[16] = {};
    wsprintfW(buffer, L"%d", value);
    SetWindowTextW(hEdit, buffer);
}

int minutes_to_seconds(int minutes)
{
    return std::max(1, minutes) * 60;
}

void mark_dirty(HWND hwnd)
{
    InvalidateRect(hwnd, NULL, TRUE);
}

void begin_phase(uint8_t mode, int minutes)
{
    timer.current_mode = mode;
    init_timer(timer, minutes_to_seconds(minutes), mode);
    start_timer(timer);
}

void advance_phase(HWND hwnd)
{
    beep_end();

    if (timer.current_mode == 0)
    {
        // Count only completed focus phases.
        cycle_count++;

        if (cycle_count % 4 == 0)
        {
            begin_phase(2, long_minutes);
        }
        else
        {
            begin_phase(1, short_minutes);
        }
    }
    else
    {
        begin_phase(0, focus_minutes);
    }

    mark_dirty(hwnd);
}

void draw_window(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT rect;
    GetClientRect(hwnd, &rect);

    HBRUSH bg = CreateSolidBrush(RGB(155, 188, 15));
    FillRect(hdc, &rect, bg);

    SetTextColor(hdc, RGB(15, 56, 15));
    SetBkMode(hdc, TRANSPARENT);

    const wchar_t* mode_str[] = {L"FOCUS", L"SHORT", L"LONG"};
    const wchar_t* status_str = timer.is_paused ? L"PAUSED" : L"RUNNING";

    int remaining = timer.total_seconds - timer.elapsed_seconds;
    if (remaining < 0)
    {
        remaining = 0;
    }

    int minutes = remaining / 60;
    int seconds = remaining % 60;

    wchar_t time_buffer[16] = {};
    wsprintfW(time_buffer, L"%02d:%02d", minutes, seconds);

    wchar_t cycle_buffer[32] = {};
    int focus_progress = (cycle_count % 4);
    wsprintfW(cycle_buffer, L"FOCUS DONE: %d/4", focus_progress);

    TextOutW(hdc, 18, 16, L"MODE:", 5);
    TextOutW(hdc, 76, 16, mode_str[timer.current_mode], lstrlenW(mode_str[timer.current_mode]));
    TextOutW(hdc, 18, 40, L"STATE:", 6);
    TextOutW(hdc, 76, 40, status_str, lstrlenW(status_str));
    TextOutW(hdc, 230, 16, time_buffer, lstrlenW(time_buffer));
    TextOutW(hdc, 200, 40, cycle_buffer, lstrlenW(cycle_buffer));

    TextOutW(hdc, 18, 68, L"Focus (min)", 11);
    TextOutW(hdc, 136, 68, L"Short (min)", 11);
    TextOutW(hdc, 254, 68, L"Long (min)", 10);

    RECT bar_outline = {18, 108, 342, 132};
    HBRUSH bar_frame = CreateSolidBrush(RGB(15, 56, 15));
    FrameRect(hdc, &bar_outline, bar_frame);

    RECT bar_fill = {20, 110, 340, 130};
    HBRUSH bar_back = CreateSolidBrush(RGB(214, 233, 145));
    FillRect(hdc, &bar_fill, bar_back);

    float progress = timer.total_seconds > 0
        ? static_cast<float>(std::min(timer.elapsed_seconds, timer.total_seconds)) / static_cast<float>(timer.total_seconds)
        : 0.0f;

    RECT bar_progress = {
        20,
        110,
        20 + static_cast<int>((bar_fill.right - bar_fill.left) * progress),
        130
    };
    HBRUSH bar_foreground = CreateSolidBrush(RGB(15, 56, 15));
    FillRect(hdc, &bar_progress, bar_foreground);

    const wchar_t* help_line_1 = L"Set minutes, then click Start";
    const wchar_t* help_line_2 = L"Resume continues after Pause";
    TextOutW(hdc, 18, 146, help_line_1, lstrlenW(help_line_1));
    TextOutW(hdc, 18, 168, help_line_2, lstrlenW(help_line_2));

    DeleteObject(bar_foreground);
    DeleteObject(bar_back);
    DeleteObject(bar_frame);
    DeleteObject(bg);
    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_CREATE:
        hFocus = CreateWindowW(L"EDIT", L"25",
                               WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
                               18, 84, 88, 24, hwnd, reinterpret_cast<HMENU>(ID_FOCUS), NULL, NULL);

        hShort = CreateWindowW(L"EDIT", L"5",
                               WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
                               136, 84, 88, 24, hwnd, reinterpret_cast<HMENU>(ID_SHORT), NULL, NULL);

        hLong = CreateWindowW(L"EDIT", L"15",
                              WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
                              254, 84, 88, 24, hwnd, reinterpret_cast<HMENU>(ID_LONG), NULL, NULL);

        CreateWindowW(L"BUTTON", L"Start", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                      18, 198, 78, 26, hwnd, reinterpret_cast<HMENU>(ID_START), NULL, NULL);

        CreateWindowW(L"BUTTON", L"Resume", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                      104, 198, 78, 26, hwnd, reinterpret_cast<HMENU>(ID_RESUME), NULL, NULL);

        CreateWindowW(L"BUTTON", L"Pause", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                      190, 198, 78, 26, hwnd, reinterpret_cast<HMENU>(ID_PAUSE), NULL, NULL);

        CreateWindowW(L"BUTTON", L"Reset", WS_VISIBLE | WS_CHILD | WS_TABSTOP,
                      276, 198, 66, 26, hwnd, reinterpret_cast<HMENU>(ID_RESET), NULL, NULL);

        set_input_value(hFocus, focus_minutes);
        set_input_value(hShort, short_minutes);
        set_input_value(hLong, long_minutes);
        init_timer(timer, minutes_to_seconds(focus_minutes), 0);
        SetTimer(hwnd, kRefreshTimerId, kRefreshIntervalMs, NULL);
        mark_dirty(hwnd);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_START:
        {
            int focus = get_input_value(hFocus);
            int short_b = get_input_value(hShort);
            int long_b = get_input_value(hLong);

            if (focus <= 0)
                focus = 25;
            if (short_b <= 0)
                short_b = 5;
            if (long_b <= 0)
                long_b = 15;

            focus_minutes = focus;
            short_minutes = short_b;
            long_minutes = long_b;

            set_input_value(hFocus, focus_minutes);
            set_input_value(hShort, short_minutes);
            set_input_value(hLong, long_minutes);

            save_config(focus_minutes, short_minutes, long_minutes);

            cycle_count = 0;
            begin_phase(0, focus_minutes);
            beep_start();
            mark_dirty(hwnd);
            break;
        }

        case ID_PAUSE:
            pause_timer(timer);
            mark_dirty(hwnd);
            break;

        case ID_RESUME:
            start_timer(timer);
            mark_dirty(hwnd);
            break;

        case ID_RESET:
            cycle_count = 0;
            init_timer(timer, minutes_to_seconds(focus_minutes), 0);
            set_input_value(hFocus, focus_minutes);
            set_input_value(hShort, short_minutes);
            set_input_value(hLong, long_minutes);
            mark_dirty(hwnd);
            break;
        }
        return 0;

    case WM_TIMER:
    {
        int previous_elapsed = timer.elapsed_seconds;
        uint8_t previous_mode = timer.current_mode;
        bool previous_paused = timer.is_paused;

        update_timer(timer);

        if (!timer.is_paused && timer.elapsed_seconds >= timer.total_seconds)
        {
            advance_phase(hwnd);
        }

        if (timer.elapsed_seconds != previous_elapsed ||
            timer.current_mode != previous_mode ||
            timer.is_paused != previous_paused)
        {
            mark_dirty(hwnd);
        }

        return 0;
    }

    case WM_PAINT:
        draw_window(hwnd);
        return 0;

    case WM_DESTROY:
        save_config(focus_minutes, short_minutes, long_minutes);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

} // namespace

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    load_config(focus_minutes, short_minutes, long_minutes);

    const wchar_t CLASS_NAME[] = L"NanoTimerWindow";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    RECT window_rect = {0, 0, kClientWidth, kClientHeight};
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&window_rect, style, FALSE);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Nano Timer",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        window_rect.right - window_rect.left,
        window_rect.bottom - window_rect.top,
        NULL,
        NULL,
        hInstance,
        NULL);

    if (hwnd == NULL)
    {
        MessageBoxW(NULL, L"Error creando ventana", L"Error", MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
