#include "console.h"

#include <algorithm>
#include <atomic>
#include <cstring>

namespace {

constexpr WORD BLANK = 0x07;  // grey on black
constexpr SHORT MIN_FONT_HEIGHT = 8;
constexpr SHORT MAX_FONT_HEIGHT = 200;

std::atomic<bool> quitFlag{false};

BOOL WINAPI onConsoleEvent(DWORD event) {
    if (event != CTRL_C_EVENT && event != CTRL_BREAK_EVENT) return FALSE;
    quitFlag = true;
    return TRUE;
}

}  // namespace

Console::Console(const wchar_t* title, bool fullscreen)
    : output_(GetStdHandle(STD_OUTPUT_HANDLE)), input_(GetStdHandle(STD_INPUT_HANDLE)) {
    SetConsoleTitleW(title);
    SetConsoleCtrlHandler(onConsoleEvent, TRUE);

    // Quick Edit would freeze the game whenever the window is clicked.
    GetConsoleMode(input_, &savedInputMode_);
    SetConsoleMode(input_, ENABLE_PROCESSED_INPUT | ENABLE_EXTENDED_FLAGS);

    savedFont_.cbSize = sizeof(savedFont_);
    GetCurrentConsoleFontEx(output_, FALSE, &savedFont_);
    GetConsoleScreenBufferInfo(output_, &savedScreen_);
    GetConsoleDisplayMode(&savedDisplayMode_);

    if (fullscreen) {
        COORD size;
        SetConsoleDisplayMode(output_, CONSOLE_FULLSCREEN_MODE, &size);
    }
    updateLayout();

    GetConsoleCursorInfo(output_, &savedCursor_);
    CONSOLE_CURSOR_INFO hidden = savedCursor_;
    hidden.bVisible = FALSE;
    SetConsoleCursorInfo(output_, &hidden);
}

Console::~Console() {
    eraseAll(savedScreen_.wAttributes);
    if (!(savedDisplayMode_ & CONSOLE_FULLSCREEN)) {
        COORD size;
        SetConsoleDisplayMode(output_, CONSOLE_WINDOWED_MODE, &size);
    }
    SetCurrentConsoleFontEx(output_, FALSE, &savedFont_);
    const SMALL_RECT& view = savedScreen_.srWindow;
    resizeGrid({static_cast<SHORT>(view.Right - view.Left + 1),
                static_cast<SHORT>(view.Bottom - view.Top + 1)});
    SetConsoleScreenBufferSize(output_, savedScreen_.dwSize);
    eraseAll(savedScreen_.wAttributes);
    SetConsoleCursorInfo(output_, &savedCursor_);
    SetConsoleMode(input_, savedInputMode_);
    SetConsoleCtrlHandler(onConsoleEvent, FALSE);
}

bool Console::quitRequested() { return quitFlag; }

bool Console::fillsScreen() const {
    DWORD mode = 0;
    GetConsoleDisplayMode(&mode);
    return (mode & CONSOLE_FULLSCREEN) || IsZoomed(GetConsoleWindow());
}

// Follows the window when it enters or leaves fullscreen.
void Console::updateLayout() {
    const bool fill = fillsScreen();
    if (layoutReady_ && fill == filled_) return;
    layoutReady_ = true;
    filled_ = fill;

    COORD grid = {SCREEN_WIDTH, SCREEN_HEIGHT};
    if (fill) {
        useLargestFont();
        const COORD largest = GetLargestConsoleWindowSize(output_);
        grid.X = std::max(grid.X, largest.X);
        grid.Y = std::max(grid.Y, largest.Y);
    } else {
        SetCurrentConsoleFontEx(output_, FALSE, &savedFont_);
    }
    resizeGrid(grid);
    origin_ = {static_cast<SHORT>((grid.X - SCREEN_WIDTH) / 2),
               static_cast<SHORT>((grid.Y - SCREEN_HEIGHT) / 2)};
    eraseAll(BLANK);
    shown_.clear();
}

// Picks the largest font at which the whole frame still fits on the screen.
void Console::useLargestFont() {
    SHORT fits = MIN_FONT_HEIGHT;
    SHORT tooBig = MAX_FONT_HEIGHT;
    while (tooBig - fits > 1) {
        const SHORT height = static_cast<SHORT>((fits + tooBig) / 2);
        setFontHeight(height);
        const COORD grid = GetLargestConsoleWindowSize(output_);
        (grid.X >= SCREEN_WIDTH && grid.Y >= SCREEN_HEIGHT ? fits : tooBig) = height;
    }
    setFontHeight(fits);
}

void Console::setFontHeight(SHORT height) {
    CONSOLE_FONT_INFOEX font = savedFont_;
    font.dwFontSize = {0, height};  // width 0: keep the font's own proportions
    SetCurrentConsoleFontEx(output_, FALSE, &font);
}

void Console::resizeGrid(COORD size) {
    // The buffer can never be smaller than the window, so shrink the window first.
    const SMALL_RECT minimal = {0, 0, 0, 0};
    const SMALL_RECT full = {0, 0, static_cast<SHORT>(size.X - 1), static_cast<SHORT>(size.Y - 1)};
    SetConsoleWindowInfo(output_, TRUE, &minimal);
    SetConsoleScreenBufferSize(output_, size);
    SetConsoleWindowInfo(output_, TRUE, &full);
}

void Console::eraseAll(WORD attributes) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(output_, &info)) return;
    const DWORD size = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
    DWORD written = 0;
    FillConsoleOutputCharacterW(output_, L' ', size, {0, 0}, &written);
    FillConsoleOutputAttribute(output_, attributes, size, {0, 0}, &written);
    SetConsoleCursorPosition(output_, {0, 0});
}

void Console::present(const Canvas& canvas) {
    updateLayout();
    const auto& cells = canvas.cells();
    const size_t bytes = cells.size() * sizeof(CHAR_INFO);
    if (shown_.size() == cells.size() && std::memcmp(shown_.data(), cells.data(), bytes) == 0) return;

    SMALL_RECT region = {origin_.X, origin_.Y, static_cast<SHORT>(origin_.X + SCREEN_WIDTH - 1),
                         static_cast<SHORT>(origin_.Y + SCREEN_HEIGHT - 1)};
    WriteConsoleOutputW(output_, cells.data(), {SCREEN_WIDTH, SCREEN_HEIGHT}, {0, 0}, &region);
    shown_ = cells;
}
