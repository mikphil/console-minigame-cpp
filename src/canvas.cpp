#include "canvas.h"

#include <algorithm>

namespace {

constexpr WORD COLOR_MASK = 0xFF;
constexpr WORD WIDE_MASK = COMMON_LVB_LEADING_BYTE | COMMON_LVB_TRAILING_BYTE;

CHAR_INFO blankCell() {
    CHAR_INFO cell{};
    cell.Char.UnicodeChar = L' ';
    cell.Attributes = static_cast<WORD>(Color::White);
    return cell;
}

}  // namespace

bool isWide(wchar_t ch) {
    return (ch >= 0x1100 && ch <= 0x115F) || (ch >= 0x2E80 && ch <= 0xA4CF) ||
           (ch >= 0xAC00 && ch <= 0xD7A3) || (ch >= 0xF900 && ch <= 0xFAFF) ||
           (ch >= 0xFE30 && ch <= 0xFE6F) || (ch >= 0xFF00 && ch <= 0xFF60) ||
           (ch >= 0xFFE0 && ch <= 0xFFE6);
}

int displayWidth(std::wstring_view text) {
    int width = 0;
    for (wchar_t ch : text) width += isWide(ch) ? 2 : 1;
    return width;
}

int spriteWidth(const Sprite& sprite) {
    int width = 0;
    for (auto line : sprite) width = std::max(width, displayWidth(line));
    return width;
}

std::wstring fitToWidth(std::wstring_view text, int columns) {
    std::wstring result;
    for (wchar_t ch : text) {
        columns -= isWide(ch) ? 2 : 1;
        if (columns < 0) break;
        result += ch;
    }
    return result;
}

Canvas::Canvas() : cells_(SCREEN_WIDTH * SCREEN_HEIGHT, blankCell()) {}

void Canvas::clear() {
    std::fill(cells_.begin(), cells_.end(), blankCell());
}

// Overwriting one half of a two-column character must blank the other half.
void Canvas::breakWidePair(int x, int y) {
    const WORD attributes = at(x, y).Attributes;
    if ((attributes & COMMON_LVB_LEADING_BYTE) && x + 1 < SCREEN_WIDTH) at(x + 1, y) = blankCell();
    if ((attributes & COMMON_LVB_TRAILING_BYTE) && x > 0) at(x - 1, y) = blankCell();
}

void Canvas::put(int x, int y, wchar_t ch, Color color) {
    const bool wide = isWide(ch);
    if (y < 0 || y >= SCREEN_HEIGHT || x < 0 || x + (wide ? 1 : 0) >= SCREEN_WIDTH) return;

    const WORD attributes = static_cast<WORD>(color);
    breakWidePair(x, y);
    at(x, y).Char.UnicodeChar = ch;
    at(x, y).Attributes = attributes;
    if (wide) {
        breakWidePair(x + 1, y);
        at(x, y).Attributes = attributes | COMMON_LVB_LEADING_BYTE;
        at(x + 1, y).Char.UnicodeChar = ch;
        at(x + 1, y).Attributes = attributes | COMMON_LVB_TRAILING_BYTE;
    }
}

void Canvas::text(int x, int y, std::wstring_view text, Color color) {
    for (wchar_t ch : text) {
        put(x, y, ch, color);
        x += isWide(ch) ? 2 : 1;
    }
}

void Canvas::centered(int y, std::wstring_view line, Color color) {
    text((SCREEN_WIDTH - displayWidth(line)) / 2, y, line, color);
}

void Canvas::sprite(int x, int y, const Sprite& sprite, Color color) {
    for (auto line : sprite) {
        int column = x;
        for (wchar_t ch : line) {
            if (ch != L' ') put(column, y, ch, color);
            column += isWide(ch) ? 2 : 1;
        }
        y++;
    }
}

void Canvas::spriteCentered(int y, const Sprite& art, Color color) {
    sprite((SCREEN_WIDTH - spriteWidth(art)) / 2, y, art, color);
}

void Canvas::separator(int x, int y, int width, Color color) {
    for (int i = 0; i < width; i++) put(x + i, y, (i == 0 || i == width - 1) ? L'+' : L'-', color);
}

void Canvas::box(int x, int y, int width, int height, Color color) {
    separator(x, y, width, color);
    separator(x, y + height - 1, width, color);
    for (int row = y + 1; row < y + height - 1; row++) {
        put(x, row, L'|', color);
        put(x + width - 1, row, L'|', color);
    }
}

void Canvas::progressBar(int y, float fraction, Color color) {
    constexpr int LENGTH = 40;
    const int filled = static_cast<int>(std::clamp(fraction, 0.0f, 1.0f) * LENGTH + 0.5f);
    centered(y, L"[" + std::wstring(filled, L'=') + std::wstring(LENGTH - filled, L' ') + L"]", color);
}

void Canvas::invert() {
    for (auto& cell : cells_) {
        const WORD color = cell.Attributes & COLOR_MASK;
        const WORD swapped = static_cast<WORD>(((color & 0x0F) << 4) | (color >> 4));
        cell.Attributes = (cell.Attributes & WIDE_MASK) | swapped;
    }
}

void Canvas::shift(int dx, int dy) {
    const auto source = cells_;
    clear();
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            const CHAR_INFO& cell = source[y * SCREEN_WIDTH + x];
            if (cell.Attributes & COMMON_LVB_TRAILING_BYTE) continue;  // restored by put()
            put(x + dx, y + dy, cell.Char.UnicodeChar, static_cast<Color>(cell.Attributes & COLOR_MASK));
        }
    }
}

void Canvas::fade(float darkness) {
    const int level = static_cast<int>(std::clamp(darkness, 0.0f, 1.0f) * 3.0f + 0.5f);
    if (level == 0) return;
    for (auto& cell : cells_) {
        WORD color = cell.Attributes & 0x0F;
        if (level == 1) color &= 0x07;
        else if (level == 2) color = color ? static_cast<WORD>(Color::DarkGray) : 0;
        else color = 0;
        cell.Attributes = (cell.Attributes & WIDE_MASK) | color;
    }
}
