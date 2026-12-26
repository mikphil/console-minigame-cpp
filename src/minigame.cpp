#include "minigame.h"

#include <algorithm>
#include <cmath>

namespace {
// Ignore Enter right after the round so that a late key press does not skip the summary.
constexpr float SUMMARY_LOCK_SECONDS = 0.5f;
}  // namespace

void MiniGame::update(float dt) {
    phaseTime_ += dt;
    shakeTime_ = std::max(0.0f, shakeTime_ - dt);

    switch (phase_) {
        case Phase::Intro: {
            const bool countdownOver = rules_.countdown > 0.0f && phaseTime_ >= rules_.countdown;
            if (countdownOver || ctx.input.pressed(VK_RETURN)) {
                phase_ = Phase::Play;
                phaseTime_ = 0.0f;
            }
            break;
        }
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

    drawBackdrop(canvas);
    if (phase_ == Phase::Intro) {
        auto lines = introLines();
        lines.push_back({L""});
        if (rules_.countdown > 0.0f) {
            const int seconds = static_cast<int>(std::ceil(rules_.countdown - phaseTime_));
            lines.push_back({L"ゲーム開始まで: " + std::to_wstring(std::max(seconds, 1)), Color::Yellow});
            lines.push_back({L"Enterキーですぐにスタート", Color::DarkGray});
        } else {
            lines.push_back({L"準備ができたら、Enterキーを押してスタート！", Color::Yellow});
        }
        drawLines(canvas, lines);
    } else {
        auto lines = summaryLines();
        lines.push_back({L""});
        lines.push_back({L"最終スコア: " + std::to_wstring(score_), Color::Yellow});
        lines.push_back({L""});
        lines.push_back({L"Enterキーで次へ"});
        drawLines(canvas, lines);
    }
}

void MiniGame::drawLines(Canvas& canvas, const std::vector<Line>& lines) const {
    int y = rules_.textRow;
    for (const auto& line : lines) canvas.centered(y++, line.text, line.color);
}

void MiniGame::addScore(int points) { score_ = std::max(0, score_ + points); }

void MiniGame::endRound() {
    if (phase_ != Phase::Play) return;
    phase_ = Phase::Summary;
    phaseTime_ = 0.0f;
    ctx.totalScore += score_;
}
