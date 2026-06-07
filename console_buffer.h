#pragma once
#include <windows.h>
#include <vector>
#include <string>

// Shared console double-buffer used by all mini-game and UI screens.
// All games run sequentially, so a single buffer is safe to share.
namespace ConsoleBuffer {

    extern std::vector<CHAR_INFO> buf;

    void Init();
    void Clear(WORD fillColor = 15);
    void Render();
    void WriteString(int x, int y, const std::string& text, WORD color);
    void WriteCentered(int y, const std::string& text, WORD color);
    void DrawAsciiArt(int x, int y, const std::vector<std::string>& art, WORD color);
    void DrawBorder(int x, int y, int width, int height, WORD color);
    void DrawSeparator(int x, int y, int width, WORD color);

} // namespace ConsoleBuffer
