// Mini-game 3: press the arrow key matching the direction the robot looks in.
#include <cmath>

#include "art.h"
#include "direction.h"
#include "minigame.h"
#include "scenes.h"

namespace {

constexpr float FEEDBACK_SECONDS = 0.5f;
constexpr int FACE_X = 10;
constexpr int FACE_Y = 1;
constexpr int EYE_LEFT_X = 13;   // inside of the eyes, relative to the face
constexpr int EYE_RIGHT_X = 34;
constexpr int EYE_Y = 7;

const Sprite FACE = {
    L"           +--------------------------------------+",
    L"           |                                      |",
    L"           |          +------------------+        |",
    L"           |          |                  |        |",
    L"  +--------+          |                  |        +-------+",
    L"  |                   +------------------+                |",
    L"  |         +---------------+    +---------------+        |",
    L"  |         |               |    |               |        |",
    L"  |         |               |    |               |        |",
    L"  |         |               |    |               |        |",
    L"  |         |               |    |               |        |",
    L"  |         +---------------+    +---------------+        |",
    L"  |                                                       |",
    L"  |                         +----+                        |",
    L"  |                         |    |                        |",
    L"  |                         +----+                        |",
    L"  |                                                       |",
    L"  |              +----------------------------+           |",
    L"  |              | | | | | | | | | | | | | | ||           |",
    L"  |              +----------------------------+           |",
    L"  +-------------------------------------------------------+",
};

const Sprite SMALL_FACE = {
    L"              _",
    L"             [ ]",
    L"  +-----------------------+",
    L"  | +-------+   +-------+ |",
    L"+-| |       |   |       | |-+",
    L"| | |       |   |       | | |",
    L"+-| |       |   |       | |-+",
    L"  | +-------+   +-------+ |",
    L"  |      [_|_|_|_|_]      |",
    L"  +-----------------------+",
};

class GazeScene : public MiniGame {
public:
    explicit GazeScene(GameContext& context)
        : MiniGame(context, {30.0f, 7}),
          gaze_(static_cast<Direction>(context.randomInt(0, DIRECTION_COUNT - 1))) {}

protected:
    // The robot looks around and the matching arrow key lights up.
    void drawTitle(Canvas& canvas, float time) const override {
        constexpr float LOOK_SECONDS = 0.8f;
        constexpr int X = 26, Y = 15;
        const auto gaze = static_cast<Direction>(static_cast<int>(time / LOOK_SECONDS) % DIRECTION_COUNT);

        drawBlockText(canvas, 1, L"ROBOT EYES", Color::Cyan);
        drawProtester(canvas, 3, SCREEN_HEIGHT - 1, TITLE_ROBOT_LEFT, time, Color::Orange);

        canvas.sprite(X, Y, SMALL_FACE, Color::White);
        for (int eyeX : {X + 5, X + 17}) {
            const int dx = gaze == Direction::Left ? 0 : gaze == Direction::Right ? 4 : 2;
            const int dy = gaze == Direction::Up ? 0 : gaze == Direction::Down ? 2 : 1;
            canvas.text(eyeX + dx, Y + 4 + dy, L"@@@", Color::Cyan);
        }

        drawKey(canvas, 67, 18, L'^', gaze == Direction::Up);
        drawKey(canvas, 61, 21, L'<', gaze == Direction::Left);
        drawKey(canvas, 67, 21, L'v', gaze == Direction::Down);
        drawKey(canvas, 73, 21, L'>', gaze == Direction::Right);
    }

    std::vector<Line> tutorial() const override {
        return {{L"ロボットゲーム", Color::Yellow},
                {L"ロボットの目の位置に合わせて矢印キーを押してください！", Color::White},
                {L"正解: +10点 (緑の目)", Color::Green},
                {L"不正解: -10点 (赤の目)", Color::Red}};
    }

    void drawBackdrop(Canvas& canvas) const override {
        for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
            for (int x = y % 4 * 2; x < SCREEN_WIDTH; x += 8) canvas.put(x, y, L'.', Color::DarkGray);
        }
    }

    void play(float dt) override {
        if (feedbackTime_ > 0.0f) {
            feedbackTime_ -= dt;
            if (feedbackTime_ <= 0.0f && correct_) lookElsewhere();
            return;
        }
        for (int key : ctx.input.presses()) {
            const auto direction = directionFromKey(key);
            if (!direction) continue;
            correct_ = *direction == gaze_;
            addScore(correct_ ? SCORE_CORRECT : SCORE_WRONG);
            if (!correct_) shake();
            feedbackTime_ = FEEDBACK_SECONDS;
            return;
        }
    }

    void drawPlay(Canvas& canvas) const override {
        drawBackdrop(canvas);
        for (int i = 0; i < static_cast<int>(FACE.size()); i++) {
            canvas.text(FACE_X, FACE_Y + i, FACE[i], Color::White);
        }

        const bool feedback = feedbackTime_ > 0.0f;
        const Color pupil = !feedback ? Color::Cyan : correct_ ? Color::Green : Color::Red;
        drawPupil(canvas, EYE_LEFT_X, pupil);
        drawPupil(canvas, EYE_RIGHT_X, pupil);

        if (feedback) {
            canvas.centered(22, correct_ ? L"正解！ +10点" : L"不正解！ -10点", pupil);
        }
        canvas.centered(23, L"Score: " + std::to_wstring(score()), Color::Yellow);
        canvas.centered(24, L"Time: " + std::to_wstring(static_cast<int>(std::ceil(remaining()))), Color::Yellow);
    }

private:
    static void drawKey(Canvas& canvas, int x, int y, wchar_t symbol, bool lit) {
        const Color color = lit ? Color::Green : Color::DarkGray;
        canvas.box(x, y, 5, 3, color);
        canvas.put(x + 2, y + 1, symbol, color);
    }

    void drawPupil(Canvas& canvas, int eyeX, Color color) const {
        const int x = FACE_X + eyeX;
        const int y = FACE_Y + EYE_Y;
        switch (gaze_) {
            case Direction::Up: canvas.text(x + 6, y, L"@@@", color); break;
            case Direction::Down: canvas.text(x + 6, y + 3, L"@@@", color); break;
            case Direction::Left: canvas.sprite(x, y + 1, {L"@@@", L"@@@"}, color); break;
            case Direction::Right: canvas.sprite(x + 12, y + 1, {L"@@@", L"@@@"}, color); break;
        }
    }

    // Always picks a different direction than the current one.
    void lookElsewhere() {
        const int offset = ctx.randomInt(1, DIRECTION_COUNT - 1);
        gaze_ = static_cast<Direction>((static_cast<int>(gaze_) + offset) % DIRECTION_COUNT);
    }

    Direction gaze_;
    bool correct_ = false;
    float feedbackTime_ = 0.0f;
};

}  // namespace

std::unique_ptr<Scene> makeGazeScene(GameContext& ctx) { return std::make_unique<GazeScene>(ctx); }
