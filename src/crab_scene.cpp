// Main game: a crab catches (or shoots) falling water drops for 20 seconds.
#include <algorithm>
#include <cmath>

#include "minigame.h"
#include "scenes.h"

namespace {

constexpr float ROUND_SECONDS = 20.0f;
constexpr float STEP = 1.0f / 60.0f;  // the simulation always advances in equal steps

constexpr int GROUND_ROW = SCREEN_HEIGHT - 1;
constexpr int CRAB_WIDTH = 21;
constexpr int CRAB_HEIGHT = 5;
constexpr float CRAB_FLOOR = GROUND_ROW - CRAB_HEIGHT;

// Units: columns, rows and seconds.
constexpr float WALK_SPEED = 54.0f;
constexpr float JUMP_SPEED = 38.0f;
constexpr float GRAVITY = 90.0f;
constexpr float BRAKE_PER_STEP = 0.5f;
constexpr float STOP_SPEED = 3.0f;

constexpr float DROP_SPEED = 24.0f;
constexpr float DROP_START_ROW = 3.0f;
constexpr int DROP_MARGIN = 10;
constexpr float SPLASH_FRAME_SECONDS = 0.1f;
constexpr int SPLASH_CENTER = 5;

constexpr float BULLET_SPEED = 30.0f;
constexpr size_t MAX_BULLETS = 10;

const Sprite CLOUDS = {
    L"   __   _     ",
    L" _(  )_( )_   ",
    L"(_   _    _)  ",
    L"  (_) (__)    ",
};

// ロ is used for the eyes because □ has no fixed width in Windows consoles.
const Sprite CRAB_STANDING = {
    L" [＼|]  ロ   ロ  [|/]",
    L"   ＼  ___＼_/__  /",
    L"     ＼|   口   |/",
    L"       |________|",
    L"       |||    |||",
};
const Sprite CRAB_WALKING = {
    CRAB_STANDING[0], CRAB_STANDING[1], CRAB_STANDING[2], CRAB_STANDING[3],
    L"       ///    ＼＼",
};

const std::vector<Sprite> SPLASH = {
    {L"     ."},
    {L"    .*."},
    {L"    *.*"},
    {L"   *   *", L"    * *"},
    {L"  *     *", L"   *   *"},
    {L"  *     *"},
};

struct Drop {
    float x, y;
    bool splashing = false;
    float splashTime = 0.0f;

    size_t splashFrame() const { return static_cast<size_t>(splashTime / SPLASH_FRAME_SECONDS); }
};

struct Bullet {
    float x, y;
    bool used = false;
};

class CrabScene : public Scene {
public:
    using Scene::Scene;

    void update(float dt) override {
        const Input& input = ctx.input;
        if (input.pressed(VK_UP) && onGround()) {
            velocityY_ = -JUMP_SPEED;
        }
        if (input.pressed(VK_DOWN) && bullets_.size() < MAX_BULLETS) {
            bullets_.push_back({x_ + CRAB_WIDTH / 2, y_ - 1.0f});
        }

        for (pendingTime_ += dt; pendingTime_ >= STEP; pendingTime_ -= STEP) step();

        timeLeft_ -= dt;
        if (timeLeft_ <= 0.0f || input.pressed(VK_RETURN)) {
            timeLeft_ = std::max(0.0f, timeLeft_);
            ctx.totalScore += score_;
            finish();
        }
    }

    void draw(Canvas& canvas) const override {
        for (int x = 0; x < SCREEN_WIDTH; x += spriteWidth(CLOUDS)) canvas.sprite(x, 1, CLOUDS, Color::White);
        for (int x = 0; x < SCREEN_WIDTH; x++) canvas.put(x, GROUND_ROW, L'=', Color::DarkGray);

        for (const Bullet& bullet : bullets_) {
            canvas.put(static_cast<int>(bullet.x), static_cast<int>(bullet.y), L'*', Color::Green);
        }
        for (const Drop& drop : drops_) {
            const int x = static_cast<int>(drop.x);
            const int y = static_cast<int>(drop.y);
            if (drop.splashing) canvas.sprite(x - SPLASH_CENTER, y, SPLASH[drop.splashFrame()], Color::Cyan);
            else canvas.put(x, y, L'|', Color::Cyan);
        }

        const bool legsApart = std::fabs(velocityX_) > 0.0f && static_cast<int>(x_ / 3.0f) % 2 == 0;
        canvas.sprite(static_cast<int>(x_), static_cast<int>(y_), legsApart ? CRAB_WALKING : CRAB_STANDING,
                      Color::Red);

        canvas.text(2, 0, L"A/D: Move  UP: Jump  DOWN: Shoot", Color::DarkGray);
        canvas.text(48, 0, L"Score: " + std::to_wstring(score_), Color::Yellow);
        canvas.text(70, 0, L"Time: " + std::to_wstring(static_cast<int>(std::ceil(timeLeft_))), Color::White);
    }

private:
    bool onGround() const { return y_ >= CRAB_FLOOR; }

    void step() {
        moveCrab();
        spawnDrops();
        for (Drop& drop : drops_) updateDrop(drop);
        for (Bullet& bullet : bullets_) updateBullet(bullet);

        drops_.erase(std::remove_if(drops_.begin(), drops_.end(),
                                    [](const Drop& d) { return d.splashing && d.splashFrame() >= SPLASH.size(); }),
                     drops_.end());
        bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(),
                                      [](const Bullet& b) { return b.used || b.y < 1.0f; }),
                       bullets_.end());
    }

    void moveCrab() {
        const int direction = (ctx.input.held('D') ? 1 : 0) - (ctx.input.held('A') ? 1 : 0);
        if (direction != 0) {
            velocityX_ = direction * WALK_SPEED;
        } else {
            velocityX_ *= BRAKE_PER_STEP;
            if (std::fabs(velocityX_) < STOP_SPEED) velocityX_ = 0.0f;
        }
        x_ += velocityX_ * STEP;
        const float limited = std::clamp(x_, 0.0f, static_cast<float>(SCREEN_WIDTH - CRAB_WIDTH));
        if (limited != x_) {
            x_ = limited;
            velocityX_ = 0.0f;
        }

        velocityY_ += GRAVITY * STEP;
        y_ += velocityY_ * STEP;
        if (y_ >= CRAB_FLOOR) {
            y_ = CRAB_FLOOR;
            velocityY_ = 0.0f;
        }
    }

    void spawnDrops() {
        spawnTimer_ -= STEP;
        if (spawnTimer_ > 0.0f) return;
        spawnTimer_ = ctx.randomFloat(0.5f, 0.6f);
        const int x = ctx.randomInt(DROP_MARGIN, SCREEN_WIDTH - 1 - DROP_MARGIN);
        drops_.push_back({static_cast<float>(x), DROP_START_ROW});
    }

    void updateDrop(Drop& drop) {
        if (drop.splashing) {
            drop.splashTime += STEP;
            return;
        }
        drop.y += DROP_SPEED * STEP;
        const bool caught = drop.x >= x_ - 1.0f && drop.x <= x_ + CRAB_WIDTH && drop.y >= y_ - 1.0f &&
                            drop.y <= y_ + CRAB_HEIGHT;
        if (caught) score_ += SCORE_CORRECT;
        if (caught || drop.y >= GROUND_ROW - 2) drop.splashing = true;
    }

    void updateBullet(Bullet& bullet) {
        bullet.y -= BULLET_SPEED * STEP;
        for (Drop& drop : drops_) {
            if (drop.splashing) continue;
            if (std::fabs(drop.x - bullet.x) > 1.0f || std::fabs(drop.y - bullet.y) > 1.0f) continue;
            drop.splashing = true;
            bullet.used = true;
            score_ += SCORE_CORRECT;
            return;
        }
    }

    float x_ = (SCREEN_WIDTH - CRAB_WIDTH) / 2.0f;
    float y_ = CRAB_FLOOR;
    float velocityX_ = 0.0f;
    float velocityY_ = 0.0f;
    std::vector<Drop> drops_;
    std::vector<Bullet> bullets_;
    float spawnTimer_ = 0.1f;
    float pendingTime_ = 0.0f;
    float timeLeft_ = ROUND_SECONDS;
    int score_ = 0;
};

}  // namespace

std::unique_ptr<Scene> makeCrabScene(GameContext& ctx) { return std::make_unique<CrabScene>(ctx); }
