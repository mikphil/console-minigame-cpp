// Mini-game 5: type the robots' slogan as fast as possible.
#include <algorithm>
#include <array>
#include <cwchar>

#include "art.h"
#include "minigame.h"
#include "scenes.h"

namespace {

constexpr float POINTS_PER_LETTER = 5.0f;  // doubled for an instant key press
constexpr float SPEED_BONUS = 5000.0f;     // divided by the total time in seconds

struct TextLine {
    std::wstring_view text;
    int indent;
};
const std::array<TextLine, 3> TEXT = {
    TextLine{L"ROBOTS HAVE RIGHTS!", 0},
    TextLine{L"ROBOTS HAVE RIGHTS!", 10},
    TextLine{L"ROBOTS HAVE RIGHTS!", 19},
};
constexpr int TEXT_X = 21;
constexpr int TEXT_Y = 3;

class TypingScene : public MiniGame {
public:
    explicit TypingScene(GameContext& context) : MiniGame(context, {0.0f, 1}) {}

protected:
    void drawTitle(Canvas& canvas, float time) const override {
        drawBlockText(canvas, 1, L"ROBOT RIGHTS", Color::Red);
        drawRobots(canvas, time);
    }

    // One line only: the raised sign of the middle robot starts right below the prompt.
    std::vector<Line> tutorial() const override {
        return {{L"タイピングゲーム：テキストを速く入力して、ロボットの権利を応援しよう！"}};
    }

    std::vector<Line> summaryLines() const override {
        wchar_t time[32];
        std::swprintf(time, 32, L"総タイム: %.1f 秒", elapsed());
        return {{L"おめでとうございます！テキストを正確に入力しました！", Color::Green},
                {L""},
                {time},
                {L"ボーナス: " + std::to_wstring(bonus_)}};
    }

    void drawBackdrop(Canvas& canvas) const override { drawRobots(canvas, 1.0f); }

    void play(float dt) override {
        sinceLastLetter_ += dt;
        for (wchar_t ch : ctx.input.typed()) {
            if (ch != TEXT[line_].text[position_]) continue;

            const float multiplier = 1.0f + std::max(0.0f, 1.0f - sinceLastLetter_);
            addScore(static_cast<int>(POINTS_PER_LETTER * multiplier));
            sinceLastLetter_ = 0.0f;

            if (++position_ < TEXT[line_].text.size()) continue;
            position_ = 0;
            if (++line_ < TEXT.size()) continue;

            bonus_ = static_cast<int>(SPEED_BONUS / std::max(1.0f, elapsed()));
            addScore(bonus_);
            endRound();
            return;
        }
    }

    void drawPlay(Canvas& canvas) const override {
        for (size_t i = 0; i < TEXT.size(); i++) {
            for (size_t j = 0; j < TEXT[i].text.size(); j++) {
                const bool done = i < line_ || (i == line_ && j < position_);
                const bool current = i == line_ && j == position_;
                wchar_t ch = TEXT[i].text[j];
                if (current && ch == L' ') ch = L'_';  // make a pending space visible
                canvas.put(TEXT_X + TEXT[i].indent + static_cast<int>(j), TEXT_Y + static_cast<int>(i), ch,
                           done ? Color::Green : current ? Color::Yellow : Color::DarkGray);
            }
        }
        canvas.centered(7, L"Score: " + std::to_wstring(score()), Color::Yellow);
        drawRobots(canvas, elapsed());
    }

private:
    static void drawRobots(Canvas& canvas, float time) {
        constexpr int BOTTOM_ROW = SCREEN_HEIGHT - 1;
        drawProtester(canvas, 2, BOTTOM_ROW, PROTEST_ROBOT_LEFT, time, Color::Cyan);
        drawProtester(canvas, 25, BOTTOM_ROW, PROTEST_ROBOT_MIDDLE, time, Color::Yellow);
        drawProtester(canvas, 54, BOTTOM_ROW, PROTEST_ROBOT_RIGHT, time, Color::Green);
    }

    size_t line_ = 0;
    size_t position_ = 0;
    float sinceLastLetter_ = 0.0f;
    int bonus_ = 0;
};

}  // namespace

std::unique_ptr<Scene> makeTypingScene(GameContext& ctx) { return std::make_unique<TypingScene>(ctx); }
