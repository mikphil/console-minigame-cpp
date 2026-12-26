#include "console.h"

#include <atomic>
#include <cstring>

namespace {

std::atomic<bool> quitFlag{false};

BOOL WINAPI onConsoleEvent(DWORD event) {
    if (event != CTRL_C_EVENT && event != CTRL_BREAK_EVENT) return FALSE;
    quitFlag = true;
    return TRUE;
}

}  // namespace

Console::Console(const wchar_t* title)
    : output_(GetStdHandle(STD_OUTPUT_HANDLE)), input_(GetStdHandle(STD_INPUT_HANDLE)) {
    SetConsoleTitleW(title);
    SetConsoleCtrlHandler(onConsoleEvent, TRUE);

    // Quick Edit would freeze the game whenever the window is clicked.
    GetConsoleMode(input_, &savedInputMode_);
    SetConsoleMode(input_, ENABLE_PROCESSED_INPUT | ENABLE_EXTENDED_FLAGS);

    resizeWindow();
    eraseAll();

    GetConsoleCursorInfo(output_, &savedCursor_);
    CONSOLE_CURSOR_INFO hidden = savedCursor_;
    hidden.bVisible = FALSE;
    SetConsoleCursorInfo(output_, &hidden);
}

Console::~Console() {
    eraseAll();
    SetConsoleCursorInfo(output_, &savedCursor_);
    SetConsoleMode(input_, savedInputMode_);
    SetConsoleCtrlHandler(onConsoleEvent, FALSE);
}

bool Console::quitRequested() { return quitFlag; }

void Console::resizeWindow() {
    // The buffer can never be smaller than the window, so shrink the window first.
    const SMALL_RECT minimal = {0, 0, 0, 0};
    const SMALL_RECT full = {0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1};
    SetConsoleWindowInfo(output_, TRUE, &minimal);
    SetConsoleScreenBufferSize(output_, {SCREEN_WIDTH, SCREEN_HEIGHT});
    SetConsoleWindowInfo(output_, TRUE, &full);
}

void Console::eraseAll() {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(output_, &info)) return;
    const DWORD size = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
    DWORD written = 0;
    FillConsoleOutputCharacterW(output_, L' ', size, {0, 0}, &written);
    FillConsoleOutputAttribute(output_, info.wAttributes, size, {0, 0}, &written);
    SetConsoleCursorPosition(output_, {0, 0});
}

void Console::present(const Canvas& canvas) {
    const auto& cells = canvas.cells();
    const size_t bytes = cells.size() * sizeof(CHAR_INFO);
    if (shown_.size() == cells.size() && std::memcmp(shown_.data(), cells.data(), bytes) == 0) return;

    SMALL_RECT region = {0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1};
    WriteConsoleOutputW(output_, cells.data(), {SCREEN_WIDTH, SCREEN_HEIGHT}, {0, 0}, &region);
    shown_ = cells;
}
