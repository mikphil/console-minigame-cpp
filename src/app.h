#pragma once
#include <memory>

#include "canvas.h"
#include "console.h"
#include "scene.h"

// Runs the main loop and switches between scenes.
class App {
public:
    App(SceneId firstScene, bool fullscreen);
    void run();

private:
    void startScene(SceneId id);
    void update(float dt);
    void draw();

    Console console_;
    Canvas canvas_;
    GameContext ctx_;
    SceneId currentId_ = SceneId::Title;
    SceneId pendingId_ = SceneId::Title;
    std::unique_ptr<Scene> scene_;
    bool leaving_ = false;
    float darkness_ = 1.0f;  // fade level: 1 = black
};
