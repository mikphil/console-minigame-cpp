#pragma once
#include <optional>
#include <windows.h>

enum class Direction { Up, Right, Down, Left };
constexpr int DIRECTION_COUNT = 4;

inline std::optional<Direction> directionFromKey(int virtualKey) {
    switch (virtualKey) {
        case VK_UP: return Direction::Up;
        case VK_RIGHT: return Direction::Right;
        case VK_DOWN: return Direction::Down;
        case VK_LEFT: return Direction::Left;
        default: return std::nullopt;
    }
}
