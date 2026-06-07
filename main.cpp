// プリプロセッサ
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>

#include "common.h"    // 共通定義（GAMESCENE enumを含む）
#include "constants.h"
#include "title.h"
#include "game.h"
#include "result.h"
#include "stopsign.h"
#include "arrows.h"
#include "typing.h"
#include "gaze.h"
#include "kioku.h"
#include "transitions.h"
#include "rankings.h"
#include "Input.h"

//==================================================
// ライブラリリンク（32/64ビットシステム用設定）
#if defined(_WIN64) || defined(_M_X64)
#ifndef _DEBUG
#define show 0
#pragma comment(lib, "./Library/HEW_x64_Release.lib")
#else
#define show 1
#pragma comment(lib, "./Library/HEW_x64_Debug.lib")
#endif
#elif defined(_WIN32) || defined(_M_IX86)
#ifndef _DEBUG
#define show 0
#pragma comment(lib, "./Library/HEW_x86_Release.lib")
#else
#define show 1
#pragma comment(lib, "./Library/HEW_x86_Debug.lib")
#endif
#endif

// 関数プロトタイプ宣言
bool HEWStartup();
bool HEWCleanup();

// *****************************************************************************
// マクロ定義
// *****************************************************************************
#define DEBUG_TIMER (500)  // FPSデバッグ出力間隔（500ミリ秒）
#define WINDOWPOS_X (275)  // ウィンドウの初期X位置
#define WINDOWPOS_Y (100)  // ウィンドウの初期Y位置

// *****************************************************************************
// 補助関数プロトタイプ
// *****************************************************************************
void WindowConsoleInitialize(void);  // コンソールウィンドウの初期化

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

#ifdef _DEBUG
void DispFPS(void);  // FPSデバッグ出力
#endif

void clearScreen();
void OtherGames();
void Init();
void Uninit();
void Update();
void Draw();

void SetScene(GAMESCENE scene);
GAMESCENE GetScene();

// *****************************************************************************
// グローバル変数
// *****************************************************************************
int g_fpsCounter;         // FPSカウンタ
int g_score = 0;          // グローバルスコア
// ミニゲーム「typing」から始め、次に「arrows」、「stopsign」、最後にメインゲーム（SCENE_GAME）
GAMESCENE g_Scene = SCENE_NONE;
GAMESCENE g_SceneNext = SCENE_TITLE;


// =============================================================================
// ミニゲームシーケンス共通クリーンアップ
// =============================================================================
static void CleanupBeforeScene() {
    SetConsoleTextAttribute(hConsole, COLOR_WHITE);
    system("cls");
    while (_kbhit()) { _getch(); }
}

// =============================================================================
// ミニゲームを順番に実行する関数
// index 0-4: mini-games, 5: input screen, 6: rankings → loops back to 0
// =============================================================================
void OtherGames()
{
    using MiniGameFn = void(*)();
    static const MiniGameFn miniGames[] = {
        arrows, stopsign, robotGazeGame, kioku, typing
    };
    static const GAMESCENE miniGameScenes[] = {
        SCENE_ARROWS, SCENE_STOPSIGN, SCENE_GAZE, SCENE_KIOKU, SCENE_TYPING
    };
    constexpr int MINI_GAME_COUNT = 5;
    static int miniGameIndex = 0;

    // Run the current mini-game when its trigger scene is active
    if (miniGameIndex < MINI_GAME_COUNT && g_SceneNext == miniGameScenes[miniGameIndex])
    {
        CleanupBeforeScene();
        miniGames[miniGameIndex]();
        miniGameIndex++;
        CleanupBeforeScene();

        if (miniGameIndex < MINI_GAME_COUNT) {
            g_Scene = miniGameScenes[miniGameIndex]; // prevent Init/Update/Draw for mini-game scenes
            SetScene(miniGameScenes[miniGameIndex]);
        } else {
            g_Scene = SCENE_NONE;
            SetScene(SCENE_INPUT);
        }
        return;
    }

    if (miniGameIndex == MINI_GAME_COUNT && g_SceneNext == SCENE_INPUT)
    {
        CleanupBeforeScene();
        ShowPlayerInputScreen(g_score);
        miniGameIndex++;
        CleanupBeforeScene();
        FadeOut();
        SetScene(SCENE_RANKINGS);
        FadeIn();
        return;
    }

    if (miniGameIndex == MINI_GAME_COUNT + 1 && g_SceneNext == SCENE_RANKINGS)
    {
        CleanupBeforeScene();
        ShowRankings();
        miniGameIndex = 0; // reset for replay
        g_score = 0;       // reset score for replay
        CleanupBeforeScene();
        FadeOut();
        SetScene(SCENE_TITLE);
        FadeIn();
    }
}
// =============================================================================
// main()関数
// =============================================================================
int main(void)
{
    int execLastTime;   // ゲームループ用タイマー
    int fpsLastTime;    // FPSデバッグ出力用タイマー
    int currentTime;    // 現在時間
    int frameCount;     // フレームカウンタ

    setcaption((char*)"AT11A241_01_AKOPIAN.MIKHAIL");  // ウィンドウタイトル

    // 高精度タイマー（1ミリ秒）設定
    timeBeginPeriod(1);
    execLastTime = fpsLastTime = timeGetTime();
    srand((UINT)execLastTime);  // 乱数ジェネレータの初期化

    currentTime = frameCount = 0;

    // ウィンドウの初期化（オプション）
    // WindowConsoleInitialize();
    HEWStartup();

    // カーソル表示をオフに
    setcursortype(NOCURSOR);
    InitKey();  // キー処理の初期化

    // メインゲームループ
    do
    {
        currentTime = timeGetTime();

        // 0.5秒ごとのFPSデバッグ出力
        if ((currentTime - fpsLastTime) >= DEBUG_TIMER)
        {
            g_fpsCounter = frameCount * 1000 / (currentTime - fpsLastTime);
            fpsLastTime = currentTime;
            frameCount = 0;
        }

        // 約16.7ミリ秒（60 FPS）経過したか
        if ((currentTime - execLastTime) >= (1000 / 60))
        {
            execLastTime = currentTime;

            // Only run Init/Update/Draw for non-mini-game scenes (TITLE, GAME, RESULT)
            if (g_Scene != SCENE_ARROWS && g_Scene != SCENE_STOPSIGN &&
                g_Scene != SCENE_GAZE   && g_Scene != SCENE_KIOKU    &&
                g_Scene != SCENE_TYPING && g_Scene != SCENE_INPUT     &&
                g_Scene != SCENE_RANKINGS)
            {
                Init();
                Update();
                Draw();
            }
            // 現在のシーンがミニゲームの場合、それを実行（一度だけ）
            OtherGames();


            frameCount++;

#ifdef _DEBUG
            //DispFPS();
#endif
        }
    } while (!inport(PK_ESC)); // ESCキーが押されるまでループ

    // カーソル表示を元に戻す
    setcursortype(NORMALCURSOR);
    timeEndPeriod(1);
    HEWCleanup();

    return 0;
}

// =============================================================================
// コンソールウィンドウの初期化
// =============================================================================
void WindowConsoleInitialize(void)
{
    HWND consoleWindow = GetConsoleWindow();
    int x = WINDOWPOS_X, y = WINDOWPOS_Y;
    SetWindowPos(consoleWindow, 0, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

    SMALL_RECT windowSize = { 0, 0, 80, 25 };
    SetConsoleWindowInfo(GetStdHandle(STD_OUTPUT_HANDLE), TRUE, &windowSize);

    COORD coord = { 80, 25 };
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE), coord);

    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 12;   // 文字の幅
    cfi.dwFontSize.Y = 24;   // 文字の高さ
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"MS Gothic");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

// 画面クリア関数
void clearScreen() {
    COORD topLeft = { 0, 0 };
    DWORD written;
    FillConsoleOutputCharacter(hConsole, ' ', 80 * 25, topLeft, &written);
    SetConsoleCursorPosition(hConsole, topLeft);
}

// =============================================================================
// 現在のシーンの初期化
// =============================================================================
void Init()
{
    // g_SceneNextが変更された場合、現在のシーンを終了し、新しいシーンを初期化
    if (g_Scene != g_SceneNext)
    {
        Uninit();
        g_Scene = g_SceneNext;
        switch (g_Scene)
        {
        case SCENE_TITLE:
            InitTitle();
            break;
        case SCENE_GAME:
            InitGame();
            break;
        case SCENE_RESULT:
            InitResult();
            break;
        default:
            break;
        }
    }
}

// =============================================================================
// 現在のシーンの終了
// =============================================================================
void Uninit()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        FinalizeTitle();
        break;
    case SCENE_GAME:
        FinalizeGame();
        break;
    case SCENE_RESULT:
        FinalizeResult();
        break;
    default:
        break;
    }
}

// =============================================================================
// 現在のシーンのロジック更新
// =============================================================================
void Update()
{
    UpdateKey();
    switch (g_Scene)
    {
    case SCENE_TITLE:
        UpdateTitle();
        break;
    case SCENE_GAME:
        UpdateGame();
        break;
    case SCENE_RESULT:
        UpdateResult();
        break;
    default:
        break;
    }
}

// =============================================================================
// 現在のシーンの描画
// =============================================================================
void Draw()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        DrawTitle();
        break;
    case SCENE_GAME:
        DrawGame();
        break;
    case SCENE_RESULT:
        DrawResult();
        break;
    default:
        break;
    }
    textcolor(WHITE);
}

// =============================================================================
// シーン切り替え関数
// =============================================================================
void SetScene(GAMESCENE scene)
{
    FadeOut();
    g_SceneNext = scene;
}

GAMESCENE GetScene()
{
    return g_Scene;
}

#ifdef _DEBUG
// =============================================================================
// FPSデバッグ出力
// =============================================================================
void DispFPS(void)
{
    textcolor(LIGHTCYAN);
    gotoxy(1, 1);
    std::cout << "FPS:" << g_fpsCounter;
    textcolor(WHITE);
}
#endif