#include <algorithm>

#include "rankings_store.h"
#include "scenes.h"

namespace {

constexpr int BOARD_X = 5;
constexpr int BOARD_WIDTH = 70;
constexpr int CHAMPION_HEIGHT = 12;
constexpr int LIST_Y = 12;
constexpr int LIST_HEIGHT = 11;
constexpr int ROWS_PER_PAGE = 7;

constexpr int RANK_X = BOARD_X + 2;
constexpr int CLASS_X = BOARD_X + 10;
constexpr int NAME_X = BOARD_X + 33;
constexpr int SCORE_X = BOARD_X + 56;
constexpr int NAME_WIDTH = 20;

const Sprite TROPHY = {
    L"   _______",
    L"  |       |",
    L" (|   #1  |)",
    L"  |_______|",
    L"     | |",
    L"   __| |__",
    L"  [       ]",
    L" [_________]",
};
const Sprite ROBOT = {
    L"   _______",
    L"  [_______]",
    L"  | @   @ |",
    L"  |______ |",
    L"  ||_|_|_||",
    L"  |_______|",
    L" /|       |]",
    L"/ | { * } | ]",
};

class RankingsScene : public Scene {
public:
    explicit RankingsScene(GameContext& context) : Scene(context), records_(loadRankings()) {}

    void update(float) override {
        const int pages = pageCount();
        if (ctx.input.pressed(VK_UP)) page_ = (page_ + pages - 1) % pages;
        if (ctx.input.pressed(VK_DOWN)) page_ = (page_ + 1) % pages;
        if (ctx.input.pressed(VK_RETURN)) finish();
    }

    void draw(Canvas& canvas) const override {
        if (records_.empty()) {
            canvas.centered(7, L"No records in rankings yet!", Color::Red);
            canvas.centered(9, L"Aim for the first high score!", Color::Yellow);
            canvas.spriteCentered(12, ROBOT, Color::Cyan);
            canvas.centered(23, L"ENTER: Return to Menu", Color::White);
            return;
        }
        drawChampion(canvas, records_.front());
        drawList(canvas);
        canvas.centered(24, L"UP/DOWN: Page | ENTER: Return to Menu", Color::White);
    }

private:
    int pageCount() const {
        return std::max(1, (static_cast<int>(records_.size()) + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE);
    }

    static void drawChampion(Canvas& canvas, const PlayerRecord& champion) {
        canvas.box(BOARD_X, 0, BOARD_WIDTH, CHAMPION_HEIGHT, Color::Yellow);
        canvas.centered(1, L"CURRENT CHAMPION", Color::Yellow);
        canvas.separator(BOARD_X, 2, BOARD_WIDTH, Color::Yellow);
        canvas.sprite(BOARD_X + 4, 3, TROPHY, Color::Yellow);
        canvas.sprite(BOARD_X + 54, 3, ROBOT, Color::Cyan);
        canvas.text(BOARD_X + 23, 5, L"Player: " + fitToWidth(champion.nickname, NAME_WIDTH), Color::White);
        canvas.text(BOARD_X + 23, 6, L"Class:  " + fitToWidth(champion.classCode, NAME_WIDTH), Color::White);
        canvas.text(BOARD_X + 23, 7, L"Score:  " + std::to_wstring(champion.score), Color::Green);
    }

    void drawList(Canvas& canvas) const {
        canvas.box(BOARD_X, LIST_Y, BOARD_WIDTH, LIST_HEIGHT, Color::Cyan);
        canvas.text(RANK_X, LIST_Y + 1, L"Rank", Color::Cyan);
        canvas.text(CLASS_X, LIST_Y + 1, L"Class", Color::Cyan);
        canvas.text(NAME_X, LIST_Y + 1, L"Name", Color::Cyan);
        canvas.text(SCORE_X, LIST_Y + 1, L"Score", Color::Cyan);
        canvas.separator(BOARD_X, LIST_Y + 2, BOARD_WIDTH, Color::Cyan);

        const int first = page_ * ROWS_PER_PAGE;
        const int last = std::min(first + ROWS_PER_PAGE, static_cast<int>(records_.size()));
        for (int i = first; i < last; i++) {
            const PlayerRecord& record = records_[i];
            const int y = LIST_Y + 3 + i - first;
            canvas.text(RANK_X, y, L"#" + std::to_wstring(i + 1), Color::White);
            canvas.text(CLASS_X, y, fitToWidth(record.classCode, NAME_WIDTH), Color::White);
            canvas.text(NAME_X, y, fitToWidth(record.nickname, NAME_WIDTH), Color::White);
            canvas.text(SCORE_X, y, std::to_wstring(record.score), Color::Green);
        }
        canvas.centered(LIST_Y + LIST_HEIGHT - 1,
                        L" Page " + std::to_wstring(page_ + 1) + L"/" + std::to_wstring(pageCount()) + L" ",
                        Color::DarkGray);
    }

    std::vector<PlayerRecord> records_;
    int page_ = 0;
};

}  // namespace

std::unique_ptr<Scene> makeRankingsScene(GameContext& ctx) { return std::make_unique<RankingsScene>(ctx); }
