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

// Windows Terminal lets a program change neither the font nor the window size.
bool runsInWindowsTerminal() {
    wchar_t name[64] = L"";
    GetClassNameW(GetConsoleWindow(), name, 64);
    return std::wstring(name) == L"PseudoConsoleWindow";
}

// Starts the same command in a classic console window and waits for it to end.
bool runInClassicConsole(int argc, wchar_t** argv) {
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (length == 0 || length == MAX_PATH) return false;

    std::wstring command = L"conhost.exe \"" + std::wstring(path) + L"\"";
    for (int i = 1; i < argc; ++i) command += L" " + std::wstring(argv[i]);

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup,
                        &process)) {
        return false;
    }
    WaitForSingleObject(process.hProcess, INFINITE);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    SceneId first = SceneId::Title;
    bool fullscreen = true;
    for (int i = 1; i < argc; ++i) {
        const std::wstring option = argv[i];
        if (option == L"--windowed") {
            fullscreen = false;
        } else if (option == L"--scene" && i + 1 < argc && SCENE_NAMES.count(argv[i + 1])) {
            first = SCENE_NAMES.at(argv[++i]);
        } else {
            std::fputs("Usage: game [--windowed] "
                       "[--scene title|crab|arrows|stopsign|gaze|memory|typing|result|name|rankings]\n",
                       stderr);
            return 1;
        }
    }

    if (fullscreen && runsInWindowsTerminal() && runInClassicConsole(argc, argv)) return 0;

    timeBeginPeriod(1);  // precise frame pacing
    App(first, fullscreen).run();
    timeEndPeriod(1);
    return 0;
}
