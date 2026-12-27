#include "minigame.h"

#include <algorithm>

namespace {
// Ignore Enter right after the round so that a late key press does not skip the summary.
constexpr float SUMMARY_LOCK_SECONDS = 0.5f;
constexpr float PROMPT_BLINK_SECONDS = 0.5f;
constexpr int TUTORIAL_ROW = 7;
}  // namespace

void MiniGame::update(float dt) {
    phaseTime_ += dt;
    shakeTime_ = std::max(0.0f, shakeTime_ - dt);

    switch (phase_) {
        case Phase::Title:
            if (ctx.input.pressed(VK_RETURN)) {
                phase_ = Phase::Play;
                phaseTime_ = 0.0f;
            }
            break;
        case Phase::Play:
            if (clockRunning()) elapsed_ += dt;
            if (rules_.duration > 0.0f) elapsed_ = std::min(elapsed_, rules_.duration);
            play(dt);
            if (phase_ == Phase::Play && rules_.duration > 0.0f && elapsed_ >= rules_.duration) endRound();
            break;
        case Phase::Summary:
            if (phaseTime_ > SUMMARY_LOCK_SECONDS && ctx.input.pressed(VK_RETURN)) finish();
            break;
    }
}

void MiniGame::draw(Canvas& canvas) const {
    if (phase_ == Phase::Play) {
        drawPlay(canvas);
        if (shaking()) canvas.shift(ctx.randomInt(-1, 1), ctx.randomInt(-1, 1));
        return;
    }

    if (phase_ == Phase::Title) {
        drawTitle(canvas, phaseTime_);
        auto lines = tutorial();
        const bool bright = static_cast<int>(phaseTime_ / PROMPT_BLINK_SECONDS) % 2 == 0;
        lines.push_back({L""});
        lines.push_back({L"Enterキーを押してスタート！", bright ? Color::Yellow : Color::Orange});
        drawLines(canvas, TUTORIAL_ROW, lines);
        return;
    }

    drawBackdrop(canvas);
    auto lines = summaryLines();
    lines.push_back({L""});
    lines.push_back({L"最終スコア: " + std::to_wstring(score_), Color::Yellow});
    lines.push_back({L""});
    lines.push_back({L"Enterキーで次へ"});
    drawLines(canvas, rules_.summaryRow, lines);
}

void MiniGame::drawLines(Canvas& canvas, int y, const std::vector<Line>& lines) {
    for (const auto& line : lines) canvas.centered(y++, line.text, line.color);
}

void MiniGame::addScore(int points) { score_ = std::max(0, score_ + points); }

void MiniGame::endRound() {
    if (phase_ != Phase::Play) return;
    phase_ = Phase::Summary;
    phaseTime_ = 0.0f;
    ctx.totalScore += score_;
}
