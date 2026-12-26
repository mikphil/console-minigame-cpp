// ROBOTS HAVE RIGHTS TOO! - console mini-game collection.
#include <cstdio>
#include <map>
#include <string>
#include <windows.h>
#include <mmsystem.h>

#include "app.h"

#pragma comment(lib, "winmm.lib")

namespace {

// Development aid: "--scene gaze" starts directly in the given scene.
const std::map<std::wstring, SceneId> SCENE_NAMES = {
    {L"title", SceneId::Title},   {L"crab", SceneId::Crab},     {L"arrows", SceneId::Arrows},
    {L"stopsign", SceneId::StopSign}, {L"gaze", SceneId::Gaze}, {L"memory", SceneId::Memory},
    {L"typing", SceneId::Typing}, {L"result", SceneId::Result}, {L"name", SceneId::NameEntry},
    {L"rankings", SceneId::Rankings},
};

}  // namespace

int wmain(int argc, wchar_t** argv) {
    SceneId first = SceneId::Title;
    if (argc == 3 && std::wstring(argv[1]) == L"--scene" && SCENE_NAMES.count(argv[2])) {
        first = SCENE_NAMES.at(argv[2]);
    } else if (argc != 1) {
        std::fputs("Usage: game [--scene title|crab|arrows|stopsign|gaze|memory|typing|result|name|rankings]\n",
                   stderr);
        return 1;
    }

    timeBeginPeriod(1);  // precise frame pacing
    App(first).run();
    timeEndPeriod(1);
    return 0;
}
