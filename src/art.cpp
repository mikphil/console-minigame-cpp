#include "art.h"

#include <map>

namespace {

const std::map<wchar_t, Sprite> GLYPHS = {
    {L'A', {L"####", L"#  #", L"####", L"#  #", L"#  #"}},
    {L'B', {L"### ", L"#  #", L"### ", L"#  #", L"####"}},
    {L'C', {L"####", L"#   ", L"#   ", L"#   ", L"####"}},
    {L'D', {L"### ", L"#  #", L"#  #", L"#  #", L"### "}},
    {L'E', {L"####", L"#   ", L"####", L"#   ", L"####"}},
    {L'G', {L"####", L"#   ", L"# ##", L"#  #", L"####"}},
    {L'H', {L"#  #", L"#  #", L"####", L"#  #", L"#  #"}},
    {L'I', {L"###", L" # ", L" # ", L" # ", L"###"}},
    {L'L', {L"#   ", L"#   ", L"#   ", L"#   ", L"####"}},
    {L'M', {L"#   #", L"## ##", L"# # #", L"#   #", L"#   #"}},
    {L'N', {L"#  #", L"## #", L"# ##", L"#  #", L"#  #"}},
    {L'O', {L"####", L"#  #", L"#  #", L"#  #", L"####"}},
    {L'P', {L"####", L"#  #", L"####", L"#   ", L"#   "}},
    {L'R', {L"### ", L"#  #", L"### ", L"#  #", L"#  #"}},
    {L'S', {L"####", L"#   ", L"####", L"   #", L"####"}},
    {L'T', {L"#####", L"  #  ", L"  #  ", L"  #  ", L"  #  "}},
    {L'Y', {L"#   #", L" # # ", L"  #  ", L"  #  ", L"  #  "}},
    {L'\'', {L"#", L"#", L" ", L" ", L" "}},
    {L' ', {L"  ", L"  ", L"  ", L"  ", L"  "}},
};

const Sprite LEFT_ARMS_DOWN = {
    L"      /_/",
    L"     (* *)",
    L"    __)#(__",
    L"   ( )...( )(_)",
    L"   || |_| ||//",
    L">==() | | ()/",
    L"    _(___)_",
    L"   [-]   [-]",
};
const Sprite LEFT_ARMS_HALF = {
    L"      /_/",
    L"     (* *)  (_)",
    L"v   __)#(__ //",
    L" ==( )...( )/",
    L"      | |",
    L"      |_|",
    L"    _(___)_",
    L"   [-]   [-]",
};
const Sprite RIGHT_ARMS_DOWN = {
    L"            _",
    L"           [ ]",
    L"          (* *)",
    L"           |>|",
    L"        __(===)__",
    L"       ||| o=o |||",
    L"     <]==| o=o |==[>",
    L"      ((((=====))))",
};
const Sprite RIGHT_ARMS_HALF = {
    L"            _",
    L"           [ ]",
    L"          (* *)",
    L"    <]==)) |>| ((==[>",
    L"        ||(===)||",
    L"         | o=o |",
    L"         | o=o |",
    L"      ((((=====))))",
};

}  // namespace

Sprite leftRobotWithSign(std::wstring_view line1, std::wstring_view line2) {
    return {
        L" ______________",
        line1,
        line2,
        L" |____________|",
        L"   || /_/ ||",
        L"   ||(* *)||",
        L"   ||_)#(_||",
        L"   ( )...( )",
        L"      | |",
        L"      |_|",
        L"    _(___)_",
        L"   [-]   [-]",
    };
}

Sprite rightRobotWithSign(std::wstring_view line1, std::wstring_view line2) {
    return {
        L"      ______________",
        line1,
        line2,
        L"      |____________|",
        L"      ||    _    ||",
        L"      ||   [ ]   ||",
        L"      ||  (* *)  ||",
        L"      ||   |>|   ||",
        L"      ||__(===)__||",
        L"         | o=o |",
        L"         | o=o |",
        L"      ((((=====))))",
    };
}

const RobotPoses TITLE_ROBOT_LEFT = {
    LEFT_ARMS_DOWN, LEFT_ARMS_HALF, leftRobotWithSign(L" |バグじゃない|", L" | 個性だ！   |")};
const RobotPoses TITLE_ROBOT_RIGHT = {
    RIGHT_ARMS_DOWN, RIGHT_ARMS_HALF, rightRobotWithSign(L"      |オイルよりも|", L"      |自由をくれ！|")};
const RobotPoses PROTEST_ROBOT_LEFT = {
    LEFT_ARMS_DOWN, LEFT_ARMS_HALF, leftRobotWithSign(L" |  ROBOTS    |", L" |HAVE RIGHTS!|")};
const RobotPoses PROTEST_ROBOT_RIGHT = {
    RIGHT_ARMS_DOWN, RIGHT_ARMS_HALF, rightRobotWithSign(L"      |    WE      |", L"      |HAVE RIGHTS!|")};
const RobotPoses PROTEST_ROBOT_MIDDLE = {
    Sprite{
        L"            __",
        L"        _  |@@|",
        L"       / ) |--| __",
        L"       ) O|----|  |   __",
        L"      / / | }{ |( )_ / _|",
        L"      )/  /|__/| (__O (_",
        L"     |/  (--)(--)   |__/",
        L"     /   _)(  )(_",
        L"        `---''---`",
    },
    Sprite{
        L"            __",
        L"    _()    |@@|",
        L"   (__V___ |--| __",
        L"      |___|----|  |   __",
        L"          | }{ |( )_ / _|",
        L"          /|__/| (__O (_",
        L"         (--)(--)   |__/",
        L"         _)(  )(_",
        L"        `---''---`",
    },
    Sprite{
        L"     ______________",
        L"     |    WE      |",
        L"     |HAVE RIGHTS!|",
        L"     |____________|",
        L"      [_|_/",
        L"       //",
        L"     _//    __",
        L"    (_|)   |@@|",
        L"     ( |__ |--| __",
        L"      (o__|----|  |   __",
        L"          | }{ |( )_ / _|",
        L"          /|__/| (__O (_",
        L"         (--)(--)   |__/",
        L"         _)(  )(_",
        L"        `---''---`",
    },
};

void drawBlockText(Canvas& canvas, int y, std::wstring_view text, Color color) {
    int width = -1;
    for (wchar_t ch : text) width += spriteWidth(GLYPHS.at(ch)) + 1;

    int x = (SCREEN_WIDTH - width) / 2;
    for (wchar_t ch : text) {
        const Sprite& glyph = GLYPHS.at(ch);
        canvas.sprite(x, y, glyph, color);
        x += spriteWidth(glyph) + 1;
    }
}

void drawProtester(Canvas& canvas, int x, int bottomRow, const RobotPoses& poses, float time, Color color) {
    constexpr float POSE_SECONDS = 0.5f;
    const Sprite& pose = poses[static_cast<size_t>(time / POSE_SECONDS) % poses.size()];
    canvas.sprite(x, bottomRow + 1 - static_cast<int>(pose.size()), pose, color);
}
