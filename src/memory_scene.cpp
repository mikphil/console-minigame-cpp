// Mini-game 4: memorise a sequence of shapes and enter it again.
#include <algorithm>
#include <array>

#include "art.h"
#include "minigame.h"
#include "scenes.h"

namespace {

constexpr float INPUT_SECONDS = 10.0f;
constexpr float SHOW_SECONDS = 3.0f;
constexpr int SEQUENCE_LENGTH = 5;
constexpr int TIME_BONUS_PER_SECOND = 10;
constexpr int CELL_WIDTH = 9;
constexpr int CHOICE_WIDTH = 12;

struct Shape {
    Sprite art;
    std::wstring_view name;
    Color color;
};
// Drawn as 5x3 sprites: the symbols ■▲● have no fixed width in Windows consoles.
const std::array<Shape, 4> SHAPES = {
    Shape{{L"#####", L"#####", L"#####"}, L"四角", Color::Cyan},
    Shape{{L"  ^", L" ^^^", L"^^^^^"}, L"三角", Color::Green},
    Shape{{L"X   X", L"  X", L"X   X"}, L"バツ", Color::Red},
    Shape{{L" OOO", L"O   O", L" OOO"}, L"丸", Color::Yellow},
};
constexpr int SHAPE_COUNT = 4;

class MemoryScene : public MiniGame {
public:
    explicit MemoryScene(GameContext& context) : MiniGame(context, {INPUT_SECONDS, 9}) {
        for (int& shape : sequence_) shape = context.randomInt(0, SHAPE_COUNT - 1);
    }

protected:
    // One robot recalls the shapes one by one, the other has forgotten them.
    void drawTitle(Canvas& canvas, float time) const override {
        constexpr float STEP_SECONDS = 0.6f;
        constexpr int THOUGHTS = 3;
        constexpr int ROBOT_ROW = SCREEN_HEIGHT - 8;
        const int step = static_cast<int>(time / STEP_SECONDS);
        const size_t pose = static_cast<size_t>(step / 2 % 2);

        drawBackdrop(canvas);
        canvas.sprite(3, ROBOT_ROW, TITLE_ROBOT_LEFT[pose], Color::Cyan);
        canvas.sprite(56, ROBOT_ROW, TITLE_ROBOT_RIGHT[pose], Color::Orange);
        canvas.text(66, ROBOT_ROW - 2, step % 2 == 0 ? L"? ? ?" : L" ? ? ", Color::Yellow);

        canvas.text(18, ROBOT_ROW - 1, L"o", Color::White);
        canvas.text(21, ROBOT_ROW - 2, L"O", Color::White);
        canvas.box(24, 13, 27, 5, Color::White);
        const int round = step / (THOUGHTS + 2);
        const int visible = std::min(step % (THOUGHTS + 2), THOUGHTS);
        for (int i = 0; i < visible; i++) {
            const Shape& shape = SHAPES[(round + i * (round % 2 + 1)) % SHAPE_COUNT];
            canvas.sprite(27 + i * 8, 14, shape.art, shape.color);
        }
        for (int i = 0; i < SHAPE_COUNT; i++) canvas.sprite(24 + i * 8, 21, SHAPES[i].art, SHAPES[i].color);
    }

    std::vector<Line> tutorial() const override {
        return {{L"図形の順番を覚えてください！"},
                {L"左右の矢印キーで選択、Enterキーで決定", Color::Green}};
    }

    std::vector<Line> summaryLines() const override {
        if (solved()) {
            return {{L"正解! おめでとうございます!", Color::Green},
                    {L"タイムボーナス: +" + std::to_wstring(bonus_), Color::Yellow}};
        }
        return {{mistake_ ? L"不正解!" : L"時間切れです!", Color::Red}};
    }

    void drawBackdrop(Canvas& canvas) const override {
        drawBlockText(canvas, 1, L"SHAPE MEMORY", Color::Cyan);
    }

    bool clockRunning() const override { return showTime_ <= 0.0f && !mistake_; }

    void play(float dt) override {
        if (showTime_ > 0.0f) {
            showTime_ -= dt;
            return;
        }
        if (mistake_) {
            if (!shaking()) endRound();
            return;
        }

        for (int key : ctx.input.presses()) {
            if (key == VK_LEFT) selected_ = (selected_ + SHAPE_COUNT - 1) % SHAPE_COUNT;
            if (key == VK_RIGHT) selected_ = (selected_ + 1) % SHAPE_COUNT;
            if (key != VK_RETURN) continue;

            if (selected_ != sequence_[entered_]) {
                mistake_ = true;
                shake();
                return;
            }
            addScore(SCORE_CORRECT);
            entered_++;
            if (solved()) {
                bonus_ = static_cast<int>(remaining() * TIME_BONUS_PER_SECOND);
                addScore(bonus_);
                endRound();
                return;
            }
        }
    }

    void drawPlay(Canvas& canvas) const override {
        drawBackdrop(canvas);
        const bool showing = showTime_ > 0.0f;
        canvas.centered(8, showing ? L"この順番を覚えてください！" : L"図形の順番を入力してください！",
                        showing ? Color::Yellow : Color::White);
        drawSequence(canvas, showing ? SEQUENCE_LENGTH : entered_);
        if (showing) return;

        drawChoices(canvas);
        canvas.centered(21, L"左右の矢印キーで選択、Enterキーで決定", Color::White);
        canvas.centered(22, L"スコア: " + std::to_wstring(score()), Color::Yellow);
        canvas.progressBar(23, remaining() / INPUT_SECONDS, Color::Green);
    }

private:
    bool solved() const { return entered_ == SEQUENCE_LENGTH; }

    void drawSequence(Canvas& canvas, int visibleCount) const {
        int x = (SCREEN_WIDTH - SEQUENCE_LENGTH * CELL_WIDTH) / 2;
        for (int i = 0; i < SEQUENCE_LENGTH; i++, x += CELL_WIDTH) {
            canvas.box(x, 9, CELL_WIDTH, 5, Color::DarkGray);
            if (i < visibleCount) {
                const Shape& shape = SHAPES[sequence_[i]];
                canvas.sprite(x + 2, 10, shape.art, shape.color);
            }
        }
    }

    void drawChoices(Canvas& canvas) const {
        int x = (SCREEN_WIDTH - SHAPE_COUNT * CHOICE_WIDTH) / 2;
        for (int i = 0; i < SHAPE_COUNT; i++, x += CHOICE_WIDTH) {
            const Shape& shape = SHAPES[i];
            const int center = x + CHOICE_WIDTH / 2;
            canvas.sprite(center - 2, 16, shape.art, shape.color);
            canvas.text(center - displayWidth(shape.name) / 2, 19, shape.name, Color::White);
            if (i == selected_) {
                canvas.text(center - 5, 17, L"[", Color::White);
                canvas.text(center + 5, 17, L"]", Color::White);
            }
        }
    }

    std::array<int, SEQUENCE_LENGTH> sequence_{};
    int entered_ = 0;
    int selected_ = 0;
    int bonus_ = 0;
    bool mistake_ = false;
    float showTime_ = SHOW_SECONDS;
};

}  // namespace

std::unique_ptr<Scene> makeMemoryScene(GameContext& ctx) { return std::make_unique<MemoryScene>(ctx); }
