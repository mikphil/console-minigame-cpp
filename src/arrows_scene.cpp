// Mini-game 1: press the shown arrows from left to right, skipping red ones.
#include <algorithm>
#include <array>

#include "art.h"
#include "direction.h"
#include "minigame.h"
#include "scenes.h"

namespace {

constexpr int SEQUENCE_LENGTH = 5;
constexpr int RED_PERCENT = 20;
constexpr float FLASH_SECONDS = 0.3f;
constexpr float DANCE_FRAME_SECONDS = 0.12f;
constexpr int ARROW_SPACING = 11;

// Indexed by Direction.
const std::array<Sprite, DIRECTION_COUNT> ARROWS = {
    Sprite{L"", L"    ^", L"   ^^^", L"  ^^^^^", L" ^^^^^^^", L"^^^^^^^^^"},
    Sprite{L"  >", L"  > >", L"  > > >", L"  > > > >", L"  > > >", L"  > >", L"  >"},
    Sprite{L"", L"vvvvvvvvv", L" vvvvvvv", L"  vvvvv", L"   vvv", L"    v"},
    Sprite{L"      <", L"    < <", L"  < < <", L"< < < <", L"  < < <", L"    < <", L"      <"},
};

const std::array<Sprite, 4> DANCER = {
    Sprite{
        L"     ,     ,",
        L"    (|____/)",
        L"     (_oo_)",
        L"       (O)",
        L"     __||__    |)",
        L"  []/______|[] /",
        L"  / |______/ |/",
        L" /    /__|",
        L"(|   /____|",
        L"   //    ||",
        L"  //      ||",
    },
    Sprite{
        L"       ,   ,",
        L"      (|__/)",
        L"       (_o_)",
        L"        (O)/",
        L"      __||    |",
        L"   []/____|[] /",
        L"   / |____/ |/",
        L"  /    /__|",
        L" (|   /____|",
        L"  //      ||",
        L" //        ||",
    },
    Sprite{
        L"     ,     ,",
        L"    (|____/)",
        L"     (_oo_)",
        L" |     (O)   /",
        L"   | __||__/",
        L"  []/______|[]",
        L"  / |______/ |",
        L" /    /__|",
        L"(|   /____|",
        L"    ||  ||",
        L"    ||  ||",
    },
    Sprite{
        L" ,   ,",
        L" (|__/)",
        L" (_o_)",
        L" | (O)",
        L" |||__",
        L" []/__|[]   /",
        L" |/ |___|  /",
        L"    /__|   |",
        L"   /____|   )",
        L"   ||   ||",
        L"   ||    ||",
    },
};

// The two frames differ in the arms and the pumping loudspeakers.
const std::array<Sprite, 2> DJ = {
    Sprite{
        L"             _",
        L"            [ ]",
        L"          d(* *)b",
        L"            |>|",
        L"       (]==(===)==[)",
        L"___________________________",
        L"|  .---.   o o o   .---.  |",
        L"| ( (O) )  = = =  ( (O) ) |",
        L"|  '---'  [_____]  '---'  |",
        L"|_________________________|",
    },
    Sprite{
        L"             _",
        L"            [ ]   [)",
        L"          d(* *)b //",
        L"            |>|  //",
        L"       (]==(===)=/",
        L"___________________________",
        L"|  .---.   o o o   .---.  |",
        L"| (( O ))  = = =  (( O )) |",
        L"|  '---'  [_____]  '---'  |",
        L"|_________________________|",
    },
};

struct Arrow {
    Direction direction;
    bool red;
    bool done = false;
};

class ArrowsScene : public MiniGame {
public:
    explicit ArrowsScene(GameContext& context) : MiniGame(context, {20.0f, 8}) { newSequence(); }

protected:
    void drawTitle(Canvas& canvas, float time) const override {
        constexpr float BEAT_SECONDS = 0.4f;
        const size_t beat = static_cast<size_t>(time / BEAT_SECONDS);

        drawBackdrop(canvas);
        drawDancers(canvas, beat);
        canvas.sprite(26, 15, DJ[beat % DJ.size()], Color::Green);

        const std::array<std::wstring_view, DIRECTION_COUNT> steps = {L"<<<", L"vvv", L"^^^", L">>>"};
        for (size_t i = 0; i < steps.size(); i++) {
            canvas.text(27 + static_cast<int>(i) * 7, 13, steps[i],
                        i == beat % steps.size() ? Color::Yellow : Color::DarkGray);
        }
    }

    std::vector<Line> tutorial() const override {
        return {{L"矢印キーでロボットと一緒にダンス！", Color::White},
                {L"左から順番に押して、赤い矢印は飛ばそう！", Color::Red}};
    }

    void drawBackdrop(Canvas& canvas) const override {
        drawBlockText(canvas, 1, L"LET'S DANCE", Color::Orange);
    }

    void play(float dt) override {
        if (flashTime_ > 0.0f) {
            flashTime_ -= dt;
            if (flashTime_ <= 0.0f) newSequence();
            return;
        }
        if (shaking()) return;
        if (mistake_) newSequence();

        for (int key : ctx.input.presses()) {
            const auto direction = directionFromKey(key);
            if (!direction) continue;

            const auto expected = nextArrow();
            if (*direction != expected->direction) {
                addScore(SCORE_WRONG);
                mistake_ = true;
                shake();
                return;
            }
            addScore(SCORE_CORRECT);
            expected->done = true;
            if (nextArrow() == sequence_.end()) {
                flashTime_ = FLASH_SECONDS;
                return;
            }
        }
    }

    void drawPlay(Canvas& canvas) const override {
        drawBackdrop(canvas);
        canvas.centered(6, L"赤い矢印を避けて！", Color::White);

        int x = (SCREEN_WIDTH - (SEQUENCE_LENGTH * ARROW_SPACING - 2)) / 2;
        for (const Arrow& arrow : sequence_) {
            const Color color = arrow.red ? Color::Red : arrow.done ? Color::Green : Color::White;
            canvas.sprite(x, 7, ARROWS[static_cast<size_t>(arrow.direction)], color);
            x += ARROW_SPACING;
        }

        drawDancers(canvas, static_cast<size_t>(elapsed() / DANCE_FRAME_SECONDS));

        canvas.centered(18, L"Score: " + std::to_wstring(score()), Color::Yellow);
        canvas.progressBar(20, remaining() / 20.0f, Color::Green);
        if (flashTime_ > 0.0f) canvas.invert();
    }

private:
    // The second robot dances half a cycle out of phase.
    static void drawDancers(Canvas& canvas, size_t frame) {
        canvas.sprite(1, 14, DANCER[frame % DANCER.size()], Color::Yellow);
        canvas.sprite(62, 14, DANCER[(frame + 2) % DANCER.size()], Color::Cyan);
    }

    std::vector<Arrow>::iterator nextArrow() {
        return std::find_if(sequence_.begin(), sequence_.end(), [](const Arrow& a) { return !a.red && !a.done; });
    }

    void newSequence() {
        mistake_ = false;
        do {
            sequence_.clear();
            for (int i = 0; i < SEQUENCE_LENGTH; i++) {
                sequence_.push_back({static_cast<Direction>(ctx.randomInt(0, DIRECTION_COUNT - 1)),
                                     ctx.randomInt(1, 100) <= RED_PERCENT});
            }
        } while (nextArrow() == sequence_.end());  // at least one arrow must be playable
    }

    std::vector<Arrow> sequence_;
    float flashTime_ = 0.0f;
    bool mistake_ = false;
};

}  // namespace

std::unique_ptr<Scene> makeArrowsScene(GameContext& ctx) { return std::make_unique<ArrowsScene>(ctx); }
