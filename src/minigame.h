#pragma once
#include <string>
#include <vector>

#include "scene.h"

constexpr int SCORE_CORRECT = 10;
constexpr int SCORE_WRONG = -10;

// Common flow of every mini-game: intro -> play -> summary. Derived classes
// only implement the rules and drawing of the round itself.
class MiniGame : public Scene {
public:
    void update(float dt) final;
    void draw(Canvas& canvas) const final;

protected:
    struct Rules {
        float duration;   // seconds; 0 = no time limit
        float countdown;  // seconds before the start; 0 = wait for Enter
        int textRow;      // first row of the intro and summary text
    };
    struct Line {
        std::wstring text;
        Color color = Color::White;
    };

    MiniGame(GameContext& context, Rules rules) : Scene(context), rules_(rules) {}

    virtual std::vector<Line> introLines() const = 0;
    virtual std::vector<Line> summaryLines() const { return {{L"ラウンド終了！"}}; }
    virtual void play(float dt) = 0;
    virtual void drawPlay(Canvas& canvas) const = 0;
    // Painted behind the intro and summary text.
    virtual void drawBackdrop(Canvas&) const {}
    virtual bool clockRunning() const { return true; }

    void addScore(int points);
    void shake() { shakeTime_ = 0.25f; }
    bool shaking() const { return shakeTime_ > 0.0f; }
    void endRound();

    int score() const { return score_; }
    float elapsed() const { return elapsed_; }
    float remaining() const { return rules_.duration - elapsed_; }

private:
    enum class Phase { Intro, Play, Summary };

    void drawLines(Canvas& canvas, const std::vector<Line>& lines) const;

    Rules rules_;
    Phase phase_ = Phase::Intro;
    float phaseTime_ = 0.0f;
    float elapsed_ = 0.0f;
    float shakeTime_ = 0.0f;
    int score_ = 0;
};
