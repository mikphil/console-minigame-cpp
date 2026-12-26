#include "scenes.h"

namespace {

wchar_t gradeFor(int score) {
    if (score >= 2000) return L'S';
    if (score >= 1500) return L'A';
    if (score >= 1000) return L'B';
    if (score >= 500) return L'C';
    return L'D';
}

class ResultScene : public Scene {
public:
    using Scene::Scene;

    void update(float) override {
        if (ctx.input.pressed(VK_RETURN)) finish();
    }

    void draw(Canvas& canvas) const override {
        canvas.centered(5, L"===========================", Color::Cyan);
        canvas.centered(6, L"GAME  COMPLETE!", Color::Cyan);
        canvas.centered(7, L"===========================", Color::Cyan);
        canvas.centered(10, L"FINAL SCORE: " + std::to_wstring(ctx.totalScore), Color::Yellow);
        canvas.centered(12, std::wstring(L"GRADE: ") + gradeFor(ctx.totalScore), Color::Green);
        canvas.centered(15, L"S >= 2000   A >= 1500   B >= 1000   C >= 500   D < 500", Color::White);
        canvas.centered(18, L"Press ENTER to continue", Color::White);
    }
};

}  // namespace

std::unique_ptr<Scene> makeResultScene(GameContext& ctx) { return std::make_unique<ResultScene>(ctx); }
