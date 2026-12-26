#pragma once
#include <memory>

#include "scene.h"

std::unique_ptr<Scene> makeTitleScene(GameContext& ctx);
std::unique_ptr<Scene> makeCrabScene(GameContext& ctx);
std::unique_ptr<Scene> makeArrowsScene(GameContext& ctx);
std::unique_ptr<Scene> makeStopSignScene(GameContext& ctx);
std::unique_ptr<Scene> makeGazeScene(GameContext& ctx);
std::unique_ptr<Scene> makeMemoryScene(GameContext& ctx);
std::unique_ptr<Scene> makeTypingScene(GameContext& ctx);
std::unique_ptr<Scene> makeResultScene(GameContext& ctx);
std::unique_ptr<Scene> makeNameEntryScene(GameContext& ctx);
std::unique_ptr<Scene> makeRankingsScene(GameContext& ctx);
