// Mini-game 2: hold Space while the sign says GO, let go when it says STOP.
#include <algorithm>
#include <cmath>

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

const Sprite ROBOT_CAR = {
    L"         _",
    L"        [ ]",
    L"       (* *)",
    L"     ___|>|__",
    L"    |  (===) |_____",
    L"  []|  ROBO-1      |)",
    L"    |_(O)______(O)_|",
};

class StopSignScene : public MiniGame {
public:
    explicit StopSignScene(GameContext& context) : MiniGame(context, {ROUND_SECONDS, 8}) {}

protected:
    // A robot car drives in on GO, waits at the STOP sign and drives on.
    void drawTitle(Canvas& canvas, float time) const override {
        constexpr float ARRIVE = 2.0f, LEAVE = 4.0f, CYCLE = 7.0f;
        constexpr float START_X = -22.0f, WAIT_X = 30.0f, SPEED = (WAIT_X - START_X) / ARRIVE;
        constexpr int ROAD_ROW = SCREEN_HEIGHT - 1;
        constexpr int GUARD_X = 54;

        const float moment = std::fmod(time, CYCLE);
        const bool go = moment < ARRIVE || moment >= LEAVE;
        const float driven = std::min(moment, ARRIVE) + std::max(0.0f, moment - LEAVE);
        const Color signal = go ? Color::Green : Color::Red;

        drawBlockText(canvas, 1, L"GO OR STOP", signal);
        for (int x = 0; x < SCREEN_WIDTH; x++) canvas.put(x, ROAD_ROW, L'=', Color::DarkGray);
        canvas.sprite(static_cast<int>(START_X + driven * SPEED), ROAD_ROW - 7, ROBOT_CAR, Color::Cyan);

        // Blank the area behind the guard so that the car passes behind the robot.
        const Sprite guard = rightRobotWithSign(go ? L"      |     GO     |" : L"      |    STOP    |",
                                                L"      |  (ROBOTS)  |");
        const int top = ROAD_ROW - static_cast<int>(guard.size());
        for (int y = top; y < ROAD_ROW; y++) canvas.text(GUARD_X + 6, y, L"              ", Color::Black);
        canvas.sprite(GUARD_X, top, guard, signal);

        drawSpaceKey(canvas, 14, go);
    }

    std::vector<Line> tutorial() const override {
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
        drawSpaceKey(canvas, 22, ctx.input.held(VK_SPACE));
    }

private:
    static void drawSpaceKey(Canvas& canvas, int y, bool held) {
        canvas.centered(y, held ? L"[######## SPACE ########]" : L"[         SPACE         ]",
                        held ? Color::Yellow : Color::DarkGray);
    }

    bool go_ = false;
    bool failed_ = false;
    float signalLeft_ = 1.0f;
    float wrongTime_ = 0.0f;
};

}  // namespace

std::unique_ptr<Scene> makeStopSignScene(GameContext& ctx) { return std::make_unique<StopSignScene>(ctx); }
