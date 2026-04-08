#include "input.h"

#ifdef _WIN32
#include <conio.h>

char get_input() {
#ifdef _WIN32
    if (_kbhit()) {
        return _getch();
    }
#endif
    return 0;
}
#endif