// console_buffer.cpp - Shared CHAR_INFO screen buffer for mini-game and UI screens
#include "console_buffer.h"
#include "constants.h"
#include <algorithm>

namespace ConsoleBuffer {

    std::vector<CHAR_INFO> buf(SCREEN_WIDTH * SCREEN_HEIGHT);

    void Init() {
        Clear();
    }

    void Clear(WORD fillColor) {
        for (auto& cell : buf) {
            cell.Char.AsciiChar = ' ';
            cell.Attributes = fillColor;
        }
    }

    void Render() {
        COORD bufferSize  = { SCREEN_WIDTH, SCREEN_HEIGHT };
        COORD bufferCoord = { 0, 0 };
        SMALL_RECT writeRegion = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
        WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE),
                            buf.data(), bufferSize, bufferCoord, &writeRegion);
    }

    void WriteString(int x, int y, const std::string& text, WORD color) {
        for (int i = 0; i < static_cast<int>(text.length()); i++) {
            int col = x + i;
            if (col >= 0 && col < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
                int idx = y * SCREEN_WIDTH + col;
                buf[idx].Char.AsciiChar = text[i];
                buf[idx].Attributes = color;
            }
        }
    }

    void WriteCentered(int y, const std::string& text, WORD color) {
        int x = std::max(0, (SCREEN_WIDTH - static_cast<int>(text.length())) / 2);
        WriteString(x, y, text, color);
    }

    void DrawAsciiArt(int x, int y, const std::vector<std::string>& art, WORD color) {
        for (int i = 0; i < static_cast<int>(art.size()); i++) {
            WriteString(x, y + i, art[i], color);
        }
    }

    void DrawBorder(int x, int y, int width, int height, WORD color) {
        for (int i = 0; i < width; i++) {
            char ch = (i == 0 || i == width - 1) ? '+' : '-';
            int top = y * SCREEN_WIDTH + x + i;
            int bot = (y + height - 1) * SCREEN_WIDTH + x + i;
            if (top >= 0 && top < (int)buf.size()) { buf[top].Char.AsciiChar = ch; buf[top].Attributes = color; }
            if (bot >= 0 && bot < (int)buf.size()) { buf[bot].Char.AsciiChar = ch; buf[bot].Attributes = color; }
        }
        for (int i = 1; i < height - 1; i++) {
            int left  = (y + i) * SCREEN_WIDTH + x;
            int right = (y + i) * SCREEN_WIDTH + x + width - 1;
            if (left  >= 0 && left  < (int)buf.size()) { buf[left].Char.AsciiChar  = '|'; buf[left].Attributes  = color; }
            if (right >= 0 && right < (int)buf.size()) { buf[right].Char.AsciiChar = '|'; buf[right].Attributes = color; }
        }
    }

    void DrawSeparator(int x, int y, int width, WORD color) {
        for (int i = 0; i < width; i++) {
            int idx = y * SCREEN_WIDTH + x + i;
            if (idx >= 0 && idx < (int)buf.size()) {
                buf[idx].Char.AsciiChar = (i == 0 || i == width - 1) ? '+' : '-';
                buf[idx].Attributes = color;
            }
        }
    }

} // namespace ConsoleBuffer
