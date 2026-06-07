#include "transitions.h"

void FadeOut(int duration_ms, int steps) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
    COORD homeCoords = { 0, 0 };

    for (int step = 0; step <= steps; step++) {
        int intensity = 15 - (15 * step) / steps;
        WORD attr = intensity;
        FillConsoleOutputAttribute(hConsole, attr, cellCount, homeCoords, &cellCount);
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms / steps));
    }
}

void FadeIn(int duration_ms, int steps) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
    COORD homeCoords = { 0, 0 };

    for (int step = 0; step <= steps; step++) {
        int intensity = (15 * step) / steps;
        WORD attr = intensity;
        FillConsoleOutputAttribute(hConsole, attr, cellCount, homeCoords, &cellCount);
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms / steps));
    }
}