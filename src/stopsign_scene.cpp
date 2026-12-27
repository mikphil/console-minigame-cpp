// Mini-game 2: hold Space while the sign says GO, let go when it says STOP.
#include "art.h"
#include "minigame.h"
#include "scenes.h"

namespace {

constexpr float ROUND_SECONDS = 10.0f;
constexpr float GO_REACTION_SECONDS = 1.0f;
constexpr float STOP_REACTION_SECONDS = 0.8f;
// Longer than any reaction time, so a sign never changes before it can be obeyed.
constexpr float MIN_SIGNAL_SECONDS = 1.5f;
constexpr float MAX_SIGNAL_SECONDS = 2.5f;
constexpr float POINTS_PER_SECOND = 10.0f;

class StopSignScene : public MiniGame {
public:
    explicit StopSignScene(GameContext& context) : MiniGame(context, {ROUND_SECONDS, 5.0f, 8}) {}

protected:
    std::vector<Line> introLines() const override {
        return {{L"スペースキーを上手に使おう！", Color::White},
                {L"GO  : スペースキーを押し続ける", Color::Green},
                {L"STOP: スペースキーを離す", Color::Red}};
    }

    std::vector<Line> summaryLines() const override {
        if (failed_) return {{L"ゲーム終了", Color::Red}};
        return {{L"クリア！おめでとうございます！", Color::Green}};
    }

    void play(float dt) override {
        signalLeft_ -= dt;
        if (signalLeft_ <= 0.0f) {
            signalLeft_ = ctx.randomFloat(MIN_SIGNAL_SECONDS, MAX_SIGNAL_SECONDS);
            const bool next = ctx.randomInt(0, 1) == 1;
            if (next != go_) wrongTime_ = 0.0f;
            go_ = next;
        }

        const bool correct = ctx.input.held(VK_SPACE) == go_;
        wrongTime_ = correct ? 0.0f : wrongTime_ + dt;
        failed_ = wrongTime_ > (go_ ? GO_REACTION_SECONDS : STOP_REACTION_SECONDS);

        if (failed_ || remaining() <= 0.0f) {
            addScore(static_cast<int>(elapsed() * POINTS_PER_SECOND));
            endRound();
        }
    }

    void drawPlay(Canvas& canvas) const override {
        const Color color = go_ ? Color::Green : Color::Red;
        canvas.progressBar(2, remaining() / ROUND_SECONDS, Color::Green);
        canvas.box(24, 6, 32, 9, color);
        drawBlockText(canvas, 8, go_ ? L"GO" : L"STOP", color);
        for (int y = 15; y < 21; y++) canvas.centered(y, L"||", Color::DarkGray);
        const bool held = ctx.input.held(VK_SPACE);
        canvas.centered(22, held ? L"[######## SPACE ########]" : L"[         SPACE         ]",
                        held ? Color::Yellow : Color::DarkGray);
    }

private:
    bool go_ = false;
    bool failed_ = false;
    float signalLeft_ = 1.0f;
    float wrongTime_ = 0.0f;
};

}  // namespace

std::unique_ptr<Scene> makeStopSignScene(GameContext& ctx) { return std::make_unique<StopSignScene>(ctx); }
