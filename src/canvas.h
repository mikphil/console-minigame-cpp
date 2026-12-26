#pragma once
#include <string>
#include <string_view>
#include <vector>
#include <windows.h>

constexpr int SCREEN_WIDTH = 80;
constexpr int SCREEN_HEIGHT = 25;

// The standard 16-colour console palette.
enum class Color : WORD {
    Black = 0,
    DarkGreen = 2,
    DarkCyan = 3,
    DarkRed = 4,
    Orange = 6,
    DarkGray = 8,
    Green = 10,
    Cyan = 11,
    Red = 12,
    Yellow = 14,
    White = 15,
};

using Sprite = std::vector<std::wstring_view>;

// Number of console columns a string occupies (Japanese characters take two).
bool isWide(wchar_t ch);
int displayWidth(std::wstring_view text);
int spriteWidth(const Sprite& sprite);
// Cuts a string so that it fits into the given number of columns.
std::wstring fitToWidth(std::wstring_view text, int columns);

// Off-screen 80x25 grid of cells. Scenes draw here and never touch the console
// directly. Every drawing call is clipped to the grid.
class Canvas {
public:
    Canvas();

    void clear();
    void put(int x, int y, wchar_t ch, Color color);
    void text(int x, int y, std::wstring_view text, Color color);
    void centered(int y, std::wstring_view text, Color color);
    // Spaces in a sprite are transparent.
    void sprite(int x, int y, const Sprite& sprite, Color color);
    void spriteCentered(int y, const Sprite& sprite, Color color);
    void box(int x, int y, int width, int height, Color color);
    void separator(int x, int y, int width, Color color);
    void progressBar(int y, float fraction, Color color);

    // Post-processing effects.
    void invert();
    void shift(int dx, int dy);
    void fade(float darkness);  // 0 = untouched, 1 = black

    const std::vector<CHAR_INFO>& cells() const { return cells_; }

private:
    CHAR_INFO& at(int x, int y) { return cells_[y * SCREEN_WIDTH + x]; }
    void breakWidePair(int x, int y);

    std::vector<CHAR_INFO> cells_;
};
