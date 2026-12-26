#pragma once
#include <vector>
#include <windows.h>

#include "canvas.h"

// Owns the console window: configures it on construction, restores the user's
// settings on destruction, and copies finished frames to the screen.
class Console {
public:
    explicit Console(const wchar_t* title);
    ~Console();
    Console(const Console&) = delete;
    Console& operator=(const Console&) = delete;

    void present(const Canvas& canvas);
    // True after Ctrl+C / Ctrl+Break.
    static bool quitRequested();

private:
    void resizeWindow();
    void eraseAll();

    HANDLE output_;
    HANDLE input_;
    DWORD savedInputMode_ = 0;
    CONSOLE_CURSOR_INFO savedCursor_{};
    std::vector<CHAR_INFO> shown_;  // last frame sent to the console
};
