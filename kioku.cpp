#include <iostream>
#include <windows.h>
#include <conio.h>
#include <chrono>
#include <vector>
#include <string>
#include <algorithm>
#include "kioku.h"
#include "constants.h"
#include "console_buffer.h"

using namespace std;
extern int g_score;


// Game timing constants
const double GAME_DURATION = 10.0;
const double START_DELAY = 3.0;
const int SEQUENCE_LENGTH = 5;

// Shape IDs
enum Shape {
    SQUARE = 0,
    TRIANGLE,
    CROSS,
    CIRCLE
};

// using ConsoleBuffer for all screen buffer operations

// 図形のシンボル（ASCIIや全角文字を使用）
const string SHAPE_SYMBOLS[] = {
    "■", // 四角
    "▲", // 三角
    "X", // バツ
    "●"  // 丸
};

// 図形に対応する色
const WORD SHAPE_COLORS[] = {
    COLOR_CYAN,   // 四角
    COLOR_GREEN,  // 三角
    COLOR_RED,    // バツ
    COLOR_YELLOW  // 丸
};

// 未入力の枠
const string EMPTY_CELL = "□";


// タイトルを描画
void drawTitle() {
    vector<string> titleArt = {
        "  ____  _                        __  __                                   ",
        " / ___|| |__   __ _ _ __   ___  | ＼/  | ___ _ __ ___   ____   _ __ _   _ ",
        "  ＼_＼| '_ ＼/ _` | '_ ＼ / _＼ ||＼/| |/ _ ＼ '_ ` _＼ / _ ＼| '__ | | | |",
        "  ___)| | | | (_|  | |_) |  __/ | |  | |  __/| | | | |   (_)  | |  | |_| |",
        " |____/|_| |_|＼__,_| .__/ ＼___||_|  |_|＼___|_| |_| |_|＼___/|_|   ＼__, |",
        "                   |_|                                              |___/ "
    };

    for (size_t i = 0; i < titleArt.size(); i++) {
        ConsoleBuffer::WriteCentered((int)(i + 2), titleArt[i], COLOR_CYAN);
    }
}

// 残り時間バーを描画
void drawProgressBarKioku(double remainingTime) {
    int barLength = 40;
    // 全体のゲーム時間中どれくらい埋まったか
    int filledBars = static_cast<int>((remainingTime / GAME_DURATION) * barLength);

    string bar = "[";
    for (int i = 0; i < barLength; i++) {
        if (i < filledBars) {
            bar += "=";
        }
        else {
            bar += " ";
        }
    }
    bar += "]";

    ConsoleBuffer::WriteCentered(SCREEN_HEIGHT - 2, bar, COLOR_GREEN);
}

// 未入力のマスや入力済みの図形を描画
void drawInputCells(int count, const vector<Shape>& playerInput) {
    int cellWidth = 3;  // 図形またはマスの幅
    int totalWidth = cellWidth * count;
    int startX = (SCREEN_WIDTH - totalWidth) / 2;

    for (int i = 0; i < count; i++) {
        int x = startX + (i * cellWidth);
        if (i < (int)playerInput.size()) {
            // 入力された図形を表示
            ConsoleBuffer::WriteString(x, 12,
                SHAPE_SYMBOLS[playerInput[i]],
                SHAPE_COLORS[playerInput[i]]);
        }
        else {
            // 未入力のマス
            ConsoleBuffer::WriteString(x, 12, EMPTY_CELL, COLOR_WHITE);
        }
    }
}

// 選択可能な図形を描画（カーソル付き）
void drawSelectableShapes(int selectedIndex) {
    int shapeCount = 4;
    int cellWidth = 10;
    int totalWidth = cellWidth * shapeCount;
    int startX = (SCREEN_WIDTH - totalWidth) / 2;
    int y = 16;

    for (int i = 0; i < shapeCount; i++) {
        int x = startX + (i * cellWidth);

        // カーソルがある図形は [ X ] のように描画
        if (i == selectedIndex) {
            string box = "[ " + SHAPE_SYMBOLS[i] + " ]";
            ConsoleBuffer::WriteString(x, y, box, SHAPE_COLORS[i]);
        }
        else {
            string shape = "  " + SHAPE_SYMBOLS[i] + "  ";
            ConsoleBuffer::WriteString(x, y, shape, SHAPE_COLORS[i]);
        }

        // 図形名（日本語）を下に表示
        string name;
        switch (i) {
        case SQUARE:   name = " 四角";   break;
        case TRIANGLE: name = " 三角";   break;
        case CROSS:    name = "バツ";   break;
        case CIRCLE:   name = "  丸";     break;
        }
        ConsoleBuffer::WriteString(x, y + 1, name, COLOR_WHITE);
    }

    // 操作説明
    ConsoleBuffer::WriteCentered(y + 3, "矢印キーで選択、ENTERキーで決定", COLOR_WHITE);
}

// ランダムに図形のシーケンスを生成
vector<Shape> generateSequence(int length) {
    vector<Shape> sequence;
    for (int i = 0; i < length; i++) {
        sequence.push_back(static_cast<Shape>(rand() % 4));
    }
    return sequence;
}

// プレイヤーに見せる図形のシーケンス
void showSequence(const vector<Shape>& sequence) {
    ConsoleBuffer::Clear();
    drawTitle();
    ConsoleBuffer::WriteCentered(10, "この順番を覚えてください！", COLOR_YELLOW);

    int cellWidth = 3;
    int totalWidth = cellWidth * (int)sequence.size();
    int startX = (SCREEN_WIDTH - totalWidth) / 2;

    for (size_t i = 0; i < sequence.size(); i++) {
        int x = startX + (int)(i * cellWidth);
        ConsoleBuffer::WriteString(x, 12,
            SHAPE_SYMBOLS[sequence[i]],
            SHAPE_COLORS[sequence[i]]);
    }

    ConsoleBuffer::Render();
    Sleep(3000);  // 3秒間表示
}

// 入力ミス時の画面揺れエフェクト
void shakeScreen() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD bufferSize = { (SHORT)SCREEN_WIDTH, (SHORT)SCREEN_HEIGHT };

    for (int i = 0; i < 5; i++) {
        COORD bufferCoord = {
            (SHORT)((rand() % 3) - 1),
            (SHORT)((rand() % 3) - 1)
        };
        SMALL_RECT writeRegion = {
            bufferCoord.X,
            bufferCoord.Y,
            (SHORT)(SCREEN_WIDTH - 1 + bufferCoord.X),
            (SHORT)(SCREEN_HEIGHT - 1 + bufferCoord.Y)
        };

        WriteConsoleOutputA(console,
            ConsoleBuffer::buf.data(),
            bufferSize,
            { 0, 0 },
            &writeRegion);
        Sleep(50);
    }

    // 画面を元に戻す
    SMALL_RECT writeRegion = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
    WriteConsoleOutputA(console,
        ConsoleBuffer::buf.data(),
        bufferSize,
        { 0, 0 },
        &writeRegion);
}

// メインのゲーム関数
void kioku() {
    // タイトルを設定
    SetConsoleTitleA("図形記憶ゲーム");
    srand(static_cast<unsigned>(time(0)));

    // カーソルを非表示
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursorInfo);

    // スコア変数
    int score = 0;

    // 開始前のカウントダウン
    for (int i = static_cast<int>(START_DELAY); i > 0; i--) {
        ConsoleBuffer::Clear();
        drawTitle();
        ConsoleBuffer::WriteCentered(10, "ゲーム開始まで：", COLOR_WHITE);
        ConsoleBuffer::WriteCentered(12, to_string(i), COLOR_YELLOW);
        ConsoleBuffer::WriteCentered(14, "図形の順番を覚えてください！", COLOR_WHITE);
        ConsoleBuffer::Render();
        Sleep(1000);
    }

    // 図形シーケンスを生成
    vector<Shape> sequence = generateSequence(SEQUENCE_LENGTH);

    // シーケンスを表示
    showSequence(sequence);

    // ゲーム開始
    ConsoleBuffer::Clear();
    drawTitle();
    ConsoleBuffer::WriteCentered(10, "入力してください！", COLOR_WHITE);

    vector<Shape> playerInput;
    int selectedShapeIndex = 0;
    bool gameOver = false;
    bool won = false;

    // ゲームタイマー
    auto startTime = std::chrono::steady_clock::now();
    double remainingTime = GAME_DURATION;

    while (!gameOver && remainingTime > 0) {
        // 残り時間を更新
        auto currentTime = std::chrono::steady_clock::now();
        double elapsedTime = std::chrono::duration<double>(currentTime - startTime).count();
        remainingTime = max(0.0, GAME_DURATION - elapsedTime);

        // 画面をクリアして更新描画
        ConsoleBuffer::Clear();
        drawTitle();
        drawProgressBarKioku(remainingTime);
        ConsoleBuffer::WriteCentered(10, "図形の順番を入力してください！", COLOR_WHITE);
        drawInputCells(SEQUENCE_LENGTH, playerInput);
        drawSelectableShapes(selectedShapeIndex);

        // スコアを表示
        ConsoleBuffer::WriteCentered(SCREEN_HEIGHT - 3,
            "スコア: " + to_string(score),
            COLOR_YELLOW);

        ConsoleBuffer::Render();

        // キー入力チェック
        if (_kbhit()) {
            int key = _getch();
            if (key == 224) {
                // 矢印キー
                key = _getch();
                switch (key) {
                case KEY_LEFT:
                    selectedShapeIndex = (selectedShapeIndex + 3) % 4;
                    break;
                case KEY_RIGHT:
                    selectedShapeIndex = (selectedShapeIndex + 1) % 4;
                    break;
                }
            }
            else if (key == 13) { // Enter
                Shape selectedShape = static_cast<Shape>(selectedShapeIndex);
                playerInput.push_back(selectedShape);

                // 正解かどうか判定
                if (playerInput.size() <= sequence.size() &&
                    selectedShape == sequence[playerInput.size() - 1]) {
                    // 正解
                    score += 10;

                    // シーケンス全体が正しく入力されたか
                    if (playerInput.size() == sequence.size()) {
                        gameOver = true;
                        won = true;
                    }
                }
                else {
                    // 不正解
                    gameOver = true;
                    won = false;
                    shakeScreen();
                }
            }
        }

        // 時間切れ
        if (remainingTime <= 0) {
            gameOver = true;
            won = false;
        }

        Sleep(30);
    }

    // ゲーム終了画面
    ConsoleBuffer::Clear();
    drawTitle();

    if (won) {
        ConsoleBuffer::WriteCentered(10, "正解! おめでとうございます!", COLOR_GREEN);
        // 残り時間によるボーナス
        int timeBonus = static_cast<int>(remainingTime * 10);
        score += timeBonus;
        ConsoleBuffer::WriteCentered(12,
            "タイムボーナス: +" + to_string(timeBonus),
            COLOR_YELLOW);
    }
    else {
        ConsoleBuffer::WriteCentered(10, "不正解! 時間切れです!", COLOR_RED);
    }
    g_score += score;

    ConsoleBuffer::WriteCentered(14,
        "最終スコア: " + to_string(score),
        COLOR_YELLOW);
    ConsoleBuffer::WriteCentered(16,
        "ENTERキーを押して終了",
        COLOR_WHITE);

    ConsoleBuffer::Render();

    // ENTERを押すと終了
    while (_getch() != 13) {}

    // カーソル表示を元に戻す
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(console, &cursorInfo);

    // バッファされたキーをクリア
    while (_kbhit()) _getch();
}
