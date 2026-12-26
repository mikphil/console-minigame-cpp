#include "art.h"
#include "scenes.h"

namespace {

const Sprite LOGO_TOP = {
    L"###  #### ###  #### ### ####",
    L"#  # #  # #  # #  #  #  #",
    L"#  # #  # ###  #  #  #  ####",
    L"###  #  # #  # #  #  #     #",
    L"#  # #### #### ####  #  ####",
};
const Sprite LOGO_BOTTOM = {
    L"#  #  #### #   # ####   ###  #  #### #  # ### ####   ### #### ####  #",
    L"#  #  #  # #   # #      #  # #  #    #  #  #  #       #  #  # #  #  #",
    L"####  #  #  # #  ####   #  # #  # ## ####  #  ####    #  #  # #  #  #",
    L"#  #  ####  # #  #      ###  #  #  # #  #  #     #    #  #  # #  #",
    L"#  #  #  #   #   ####   #  # #  #### #  #  #  ####    #  #### ####  #",
};

struct MenuItem {
    std::wstring_view label;
    SceneId target;
    Color selected;
    Color idle;
};
const std::vector<MenuItem> MENU = {
    {L"Start", SceneId::Crab, Color::Red, Color::DarkRed},
    {L"Rankings", SceneId::Rankings, Color::Cyan, Color::DarkCyan},
    {L"Exit", SceneId::Quit, Color::Green, Color::DarkGreen},
};

class TitleScene : public Scene {
public:
    using Scene::Scene;

    void update(float dt) override {
        time_ += dt;
        const int count = static_cast<int>(MENU.size());
        if (ctx.input.pressed(VK_UP)) selected_ = (selected_ + count - 1) % count;
        if (ctx.input.pressed(VK_DOWN)) selected_ = (selected_ + 1) % count;
        if (ctx.input.pressed(VK_RETURN)) finish(MENU[selected_].target);
    }

    void draw(Canvas& canvas) const override {
        canvas.spriteCentered(1, LOGO_TOP, Color::Green);
        canvas.spriteCentered(7, LOGO_BOTTOM, Color::Green);
        drawProtester(canvas, 2, 23, TITLE_ROBOT_LEFT, time_, Color::Cyan);
        drawProtester(canvas, 55, 23, TITLE_ROBOT_RIGHT, time_, Color::Cyan);

        int y = 13;
        for (int i = 0; i < static_cast<int>(MENU.size()); i++, y += 4) {
            const MenuItem& item = MENU[i];
            const Color color = i == selected_ ? item.selected : item.idle;
            const int width = displayWidth(item.label) + 4;
            const int x = (SCREEN_WIDTH - width) / 2;
            canvas.box(x, y, width, 3, color);
            canvas.text(x + 2, y + 1, item.label, color);
            if (i == selected_) canvas.text(x - 2, y + 1, L">", color);
        }
    }

private:
    int selected_ = 0;
    float time_ = 0.0f;
};

}  // namespace

std::unique_ptr<Scene> makeTitleScene(GameContext& ctx) { return std::make_unique<TitleScene>(ctx); }
