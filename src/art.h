#pragma once
#include <array>
#include <string_view>

#include "canvas.h"

// Five-row block lettering in the style of the title logo.
void drawBlockText(Canvas& canvas, int y, std::wstring_view text, Color color);

// Protesting robots: arms down, arms half raised, holding a sign. The title
// screen and the typing game use the same robots with different signs.
using RobotPoses = std::array<Sprite, 3>;
extern const RobotPoses TITLE_ROBOT_LEFT;
extern const RobotPoses TITLE_ROBOT_RIGHT;
extern const RobotPoses PROTEST_ROBOT_LEFT;
extern const RobotPoses PROTEST_ROBOT_MIDDLE;
extern const RobotPoses PROTEST_ROBOT_RIGHT;

// A robot holding a two-line sign. Lines must match the sprite's sign frame:
// left " |            |", right "      |            |".
Sprite leftRobotWithSign(std::wstring_view line1, std::wstring_view line2);
Sprite rightRobotWithSign(std::wstring_view line1, std::wstring_view line2);

// Draws the pose for the given moment so that the robot's feet stay on bottomRow.
void drawProtester(Canvas& canvas, int x, int bottomRow, const RobotPoses& poses, float time, Color color);
