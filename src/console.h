#pragma once
#include <vector>
#include <windows.h>

#include "canvas.h"

// Owns the console window: configures it on construction, restores the user's
// settings on destruction, and copies finished frames to the screen. When the
// window is fullscreen or maximized, the font grows to fill it and the frame is
// centred; the player can switch with F11 or Alt+Enter at any time.
class Console {
public:
    Console(const wchar_t* title, bool fullscreen);
    ~Console();
    Console(const Console&) = delete;
    Console& operator=(const Console&) = delete;

    void present(const Canvas& canvas);
    // True after Ctrl+C / Ctrl+Break.
    static bool quitRequested();

private:
    bool fillsScreen() const;
    void updateLayout();
    void useLargestFont();
    void setFontHeight(SHORT height);
    void resizeGrid(COORD size);
    void eraseAll(WORD attributes);

    HANDLE output_;
    HANDLE input_;
    DWORD savedInputMode_ = 0;
    CONSOLE_CURSOR_INFO savedCursor_{};
    CONSOLE_FONT_INFOEX savedFont_{};
    CONSOLE_SCREEN_BUFFER_INFO savedScreen_{};
    DWORD savedDisplayMode_ = 0;

    bool layoutReady_ = false;
    bool filled_ = false;  // layout currently applied: whole screen or 80x25 window
    COORD origin_{};       // where the frame starts in the console buffer
    std::vector<CHAR_INFO> shown_;  // last frame sent to the console
};
