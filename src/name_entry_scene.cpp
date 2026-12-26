#include <array>

#include "rankings_store.h"
#include "scenes.h"

namespace {

constexpr int MAX_FIELD_WIDTH = 20;  // in columns: a Japanese character counts as two
constexpr int LEFT = 10;

struct Field {
    std::wstring_view prompt;
    std::wstring value;
};

class NameEntryScene : public Scene {
public:
    using Scene::Scene;

    void update(float) override {
        if (active_ == fields_.size()) {
            if (ctx.input.pressed(VK_RETURN)) finish();
            return;
        }
        for (wchar_t ch : ctx.input.typed()) {
            std::wstring& value = fields_[active_].value;
            if (ch == L'\r') {
                if (value.empty()) continue;
                if (++active_ == fields_.size()) {
                    saved_ = appendRanking({fields_[0].value, fields_[1].value, ctx.totalScore});
                    return;
                }
            } else if (ch == L'\b') {
                if (!value.empty()) value.pop_back();
            } else if (ch >= L' ' && ch != 0x7F && displayWidth(value) + (isWide(ch) ? 2 : 1) <= MAX_FIELD_WIDTH) {
                // Control characters are rejected: a tab would corrupt the rankings file.
                value += ch;
            }
        }
    }

    void draw(Canvas& canvas) const override {
        canvas.text(LEFT, 3, L"===== ゲーム終了！ =====", Color::Cyan);
        canvas.text(LEFT, 5, L"合計スコア: " + std::to_wstring(ctx.totalScore), Color::Yellow);

        int y = 8;
        for (size_t i = 0; i < fields_.size() && i <= active_; i++, y += 3) {
            canvas.text(LEFT, y, fields_[i].prompt, Color::White);
            canvas.text(LEFT + 2, y + 1, L"> " + fields_[i].value + (i == active_ ? L"_" : L""),
                        i == active_ ? Color::Yellow : Color::Green);
        }
        if (active_ < fields_.size()) return;

        canvas.text(LEFT, 15, saved_ ? L"結果が保存されました。" : L"ランキングのファイルに保存できませんでした！",
                    saved_ ? Color::Green : Color::Red);
        canvas.text(LEFT, 17, L"続けるには Enter を押してください", Color::White);
    }

private:
    std::array<Field, 2> fields_ = {Field{L"クラス記号を入力してください:", L""},
                                    Field{L"名前（ニックネーム）を入力してください:", L""}};
    size_t active_ = 0;  // equals the field count once everything is entered
    bool saved_ = false;
};

}  // namespace

std::unique_ptr<Scene> makeNameEntryScene(GameContext& ctx) { return std::make_unique<NameEntryScene>(ctx); }
