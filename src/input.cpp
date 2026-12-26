#include "input.h"

#include <algorithm>

void Input::poll() {
    discard();

    const HANDLE console = GetStdHandle(STD_INPUT_HANDLE);
    DWORD pending = 0;
    while (GetNumberOfConsoleInputEvents(console, &pending) && pending > 0) {
        INPUT_RECORD records[64];
        DWORD count = 0;
        if (!ReadConsoleInputW(console, records, 64, &count)) return;

        for (DWORD i = 0; i < count; i++) {
            if (records[i].EventType == FOCUS_EVENT) {
                // Key-up events are lost while another window has the focus.
                if (!records[i].Event.FocusEvent.bSetFocus) held_.fill(false);
                continue;
            }
            if (records[i].EventType != KEY_EVENT) continue;

            const KEY_EVENT_RECORD& key = records[i].Event.KeyEvent;
            const int code = key.wVirtualKeyCode & 0xFF;
            if (!key.bKeyDown) {
                held_[code] = false;
                continue;
            }
            if (code != 0 && !held_[code]) {
                held_[code] = true;
                presses_.push_back(code);
            }
            if (key.uChar.UnicodeChar != 0) typed_.push_back(key.uChar.UnicodeChar);
        }
    }
}

void Input::discard() {
    presses_.clear();
    typed_.clear();
}

bool Input::pressed(int virtualKey) const {
    return std::find(presses_.begin(), presses_.end(), virtualKey) != presses_.end();
}
