#pragma once
#include <array>
#include <vector>
#include <windows.h>

// Keyboard state built from console key events. Unlike GetAsyncKeyState it
// ignores keys typed into other windows; unlike _kbhit/_getch it knows when a
// key is held or released.
class Input {
public:
    // Reads everything that happened since the previous call. Once per frame.
    void poll();
    // Forgets this frame's key presses (used while a transition is playing).
    void discard();

    bool held(int virtualKey) const { return held_[virtualKey & 0xFF]; }
    bool pressed(int virtualKey) const;
    // Keys that went down this frame, in order, without auto-repeat.
    const std::vector<int>& presses() const { return presses_; }
    // Characters typed this frame, including auto-repeat and backspace.
    const std::vector<wchar_t>& typed() const { return typed_; }

private:
    std::array<bool, 256> held_{};
    std::vector<int> presses_;
    std::vector<wchar_t> typed_;
};
