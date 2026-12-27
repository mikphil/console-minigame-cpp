#include "app.h"

#include <algorithm>
#include <chrono>
#include <thread>

#include "scenes.h"

namespace {

constexpr float FADE_SECONDS = 0.25f;
constexpr float MAX_FRAME_SECONDS = 0.1f;  // a stall must not make the game jump ahead
constexpr std::chrono::microseconds FRAME_TIME{1'000'000 / 60};

std::unique_ptr<Scene> createScene(SceneId id, GameContext& ctx) {
    switch (id) {
        case SceneId::Title: return makeTitleScene(ctx);
        case SceneId::Crab: return makeCrabScene(ctx);
        case SceneId::Arrows: return makeArrowsScene(ctx);
        case SceneId::StopSign: return makeStopSignScene(ctx);
        case SceneId::Gaze: return makeGazeScene(ctx);
        case SceneId::Memory: return makeMemoryScene(ctx);
        case SceneId::Typing: return makeTypingScene(ctx);
        case SceneId::Result: return makeResultScene(ctx);
        case SceneId::NameEntry: return makeNameEntryScene(ctx);
        case SceneId::Rankings: return makeRankingsScene(ctx);
        case SceneId::Quit: break;
    }
    return nullptr;
}

SceneId sceneAfter(SceneId id) {
    if (id == SceneId::Rankings) return SceneId::Title;
    return static_cast<SceneId>(static_cast<int>(id) + 1);
}

}  // namespace

App::App(SceneId firstScene, bool fullscreen) : console_(L"ROBOTS HAVE RIGHTS TOO!", fullscreen) {
    startScene(firstScene);
}

void App::startScene(SceneId id) {
    if (id == SceneId::Title) ctx_.totalScore = 0;
    currentId_ = id;
    scene_ = createScene(id, ctx_);
    leaving_ = false;
}

void App::run() {
    using Clock = std::chrono::steady_clock;
    auto previous = Clock::now();
    while (scene_ && !Console::quitRequested()) {
        const auto now = Clock::now();
        const float dt = std::chrono::duration<float>(now - previous).count();
        previous = now;

        update(std::min(dt, MAX_FRAME_SECONDS));
        draw();
        std::this_thread::sleep_until(now + FRAME_TIME);
    }
}

void App::update(float dt) {
    ctx_.input.poll();

    if (leaving_) {
        darkness_ += dt / FADE_SECONDS;
        if (darkness_ >= 1.0f) {
            darkness_ = 1.0f;
            startScene(pendingId_);
        }
        return;
    }
    if (darkness_ > 0.0f) {
        darkness_ = std::max(0.0f, darkness_ - dt / FADE_SECONDS);
        ctx_.input.discard();
    }

    if (ctx_.input.pressed(VK_ESCAPE)) {
        pendingId_ = currentId_ == SceneId::Title ? SceneId::Quit : SceneId::Title;
        leaving_ = true;
        return;
    }

    scene_->update(dt);
    if (scene_->finished()) {
        pendingId_ = scene_->destination().value_or(sceneAfter(currentId_));
        leaving_ = true;
    }
}

void App::draw() {
    canvas_.clear();
    if (scene_) scene_->draw(canvas_);
    canvas_.fade(darkness_);
    console_.present(canvas_);
}
