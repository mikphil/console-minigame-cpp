#pragma once
#include <windows.h>

// Screen layout
constexpr int SCREEN_WIDTH  = 80;
constexpr int SCREEN_HEIGHT = 25;

// Windows console color palette (bright / standard variants)
constexpr WORD COLOR_BLACK    = 0;
constexpr WORD COLOR_DARKGRAY = 8;
constexpr WORD COLOR_WHITE    = 15;
constexpr WORD COLOR_RED      = 12;
constexpr WORD COLOR_GREEN    = 10;
constexpr WORD COLOR_YELLOW   = 14;
constexpr WORD COLOR_CYAN     = 11;
constexpr WORD COLOR_MAGENTA  = 13;
constexpr WORD COLOR_BLUE     = 9;

// Dark (non-bright) color variants used for unselected UI elements
constexpr WORD COLOR_DARKRED   = 4;
constexpr WORD COLOR_DARKGREEN = 2;
constexpr WORD COLOR_DARKCYAN  = 3;

// Windows extended key codes
constexpr int KEY_EXTENDED  = 224;
constexpr int KEY_UP        = 72;
constexpr int KEY_DOWN      = 80;
constexpr int KEY_LEFT      = 75;
constexpr int KEY_RIGHT     = 77;
constexpr int KEY_ENTER     = 13;
constexpr int KEY_SPACE     = 32;
constexpr int KEY_ESC       = 27;
constexpr int KEY_BACKSPACE = 8;

// Per-game score values
constexpr int SCORE_CORRECT = 10;
constexpr int SCORE_WRONG   = -10;

// Input field character limit
constexpr int MAX_INPUT_LENGTH = 20;
