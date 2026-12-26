#pragma once
#include <optional>
#include <random>

#include "canvas.h"
#include "input.h"

enum class SceneId {
    // A full run plays the scenes from Crab to Rankings in this order.
    Title,
    Crab,
    Arrows,
    StopSign,
    Gaze,
    Memory,
    Typing,
    Result,
    NameEntry,
    Rankings,
    Quit,
};

// State shared by all scenes.
struct GameContext {
    Input input;
    std::mt19937 rng{std::random_device{}()};
    int totalScore = 0;

    int randomInt(int min, int max) { return std::uniform_int_distribution<int>(min, max)(rng); }
    float randomFloat(float min, float max) { return std::uniform_real_distribution<float>(min, max)(rng); }
};

// One screen of the game. Scenes never block: update() advances the state by
// dt seconds and draw() paints the current state.
class Scene {
public:
    explicit Scene(GameContext& context) : ctx(context) {}
    virtual ~Scene() = default;

    virtual void update(float dt) = 0;
    virtual void draw(Canvas& canvas) const = 0;

    bool finished() const { return finished_; }
    // Explicit destination; empty means "the next scene in order".
    std::optional<SceneId> destination() const { return destination_; }

protected:
    void finish() { finished_ = true; }
    void finish(SceneId destination) {
        finished_ = true;
        destination_ = destination;
    }

    GameContext& ctx;

private:
    bool finished_ = false;
    std::optional<SceneId> destination_;
};
