#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <sstream>
#include "stopsign.h"



using namespace std;
extern int g_score;

const double GAME_DURATION = 10; // ゲーム時間（秒）
const double START_DELAY = 5.0;   // スタート前の待機時間
const double STOP_GRACE_PERIOD = 0.35; // "STOP"後にスペースキーを離す猶予時間
const double GO_REACTION_TIME = 0.5; // "GO"後にスペースキーを押すまでの反応時間
const int PROGRESS_BAR_LENGTH = 40; // 時間バーの長さ


// テキスト色設定関数
void setTextColor(int color) {
    SetConsoleTextAttribute(hConsole, color);
}

// センタリング表示関数
void printCentered(const string& text, int color, int yOffset) {
    int width = 60;
    int padding = max(0, (width - static_cast<int>(text.length())) / 2);

    COORD pos;
    pos.X = padding;
    pos.Y = yOffset;

    setTextColor(color);
    SetConsoleCursorPosition(hConsole, pos);
    cout << text;
    setTextColor(15);
}

// 画面クリア関数
void clearScreenStopsign() {
    COORD topLeft = { 0, 0 };
    DWORD written;
    FillConsoleOutputCharacter(hConsole, ' ', 80 * 25, topLeft, &written);
    SetConsoleCursorPosition(hConsole, topLeft);
}

// カーソル非表示関数
void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.bVisible = FALSE;
    cursorInfo.dwSize = 1;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// 精確な時間（秒）を取得する関数
double getTimeInSeconds() {
    LARGE_INTEGER frequency, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) / frequency.QuadPart;
}

// 時間バー表示関数
void drawProgressBar(double remainingTime) {
    int filledBars = static_cast<int>((remainingTime / GAME_DURATION) * PROGRESS_BAR_LENGTH);
    string progressBar = "[" + string(filledBars, '=') + string(PROGRESS_BAR_LENGTH - filledBars, ' ') + "]";

    printCentered(progressBar, 10, 2); // 緑色の時間バー
}

void stopsign() {
    setlocale(LC_ALL, "");
    srand(time(0));
    hideCursor(); // カーソルを非表示

    bool gameOver = false; // ゲーム終了フラグ
    string currentSignal = "STOP"; // 初期信号
    bool holdingSpace = false; // スペースキー押下フラグ
    double signalStartTime = 0; // 信号表示開始時間
    bool spacePressedOnGo = false; // "GO"でスペースキーが押されたフラグ

    // スタート前のカウントダウン（5...4...3...2...1...）
    for (int i = static_cast<int>(START_DELAY); i > 0; i--) {
        clearScreenStopsign();
        printCentered("ゲーム開始まで：", 15, 8);
        printCentered(to_string(i), 14, 10); // カウントダウンは黄色
        printCentered("スペースキーを上手に使おう！", 15, 12);
        Sleep(1000);
    }

    clearScreenStopsign();
    double startTime = getTimeInSeconds();
    double remainingTime = GAME_DURATION;
    double lastSignalChange = startTime;
    double elapsedTime = 0; // 経過時間を保存する変数

    while (!gameOver && remainingTime > 0) {
        elapsedTime = getTimeInSeconds() - startTime;
        remainingTime = max(0.0, GAME_DURATION - elapsedTime);

        // 0.8～1.5秒ごとにランダムに信号を変更
        if (getTimeInSeconds() - lastSignalChange >= (0.8 + (rand() % 8) / 10.0)) {
            currentSignal = (rand() % 2 == 0) ? "STOP" : "GO";
            lastSignalChange = getTimeInSeconds();
            signalStartTime = lastSignalChange; // 信号表示開始時間を記録
            spacePressedOnGo = false; // "GO"でのスペースキー押下フラグをリセット
        }

        // 時間バーを更新
        drawProgressBar(remainingTime);

        // 信号を表示
        printCentered("信号: " + currentSignal, (currentSignal == "GO" ? 10 : 12), 10);

        if (_kbhit()) {
            char key = _getch();
            if (key == ' ') { // スペースキーが押された
                holdingSpace = true;
                if (currentSignal == "GO") {
                    spacePressedOnGo = true; // プレイヤーが"GO"に反応したことを記録
                }
            }
        }
        else {
            holdingSpace = false; // スペースキーが離された
        }

        // "GO"後0.25秒以内にスペースキーが押されたか確認
        if (currentSignal == "GO" && !spacePressedOnGo) {
            if (getTimeInSeconds() - signalStartTime > GO_REACTION_TIME) {
                gameOver = true; // 反応遅延による敗北
            }
        }

        // "STOP"中に0.25秒以上スペースキーが押されているか確認
        if (currentSignal == "STOP" && holdingSpace) {
            if (getTimeInSeconds() - signalStartTime > STOP_GRACE_PERIOD) {
                gameOver = true; // スペースキー長押しによる敗北
            }
        }

        Sleep(30);
    }

    clearScreenStopsign(); // 最終画面表示前にクリア

    int score;
    if (gameOver) {
        score = static_cast<int>(elapsedTime * 10); // スコア = 経過時間 * 10
    }
    else {
        score = 100; // ゲーム完了 - 100ポイント獲得
    }

    // 最終結果表示
    printCentered("ゲーム終了", 15, 8);
    printCentered("最終スコア: " + to_string(score), 15, 10);
    printCentered("Enterキーで終了", 15, 12);
    g_score += score;

    while (_getch() != 13) {} // 終了前にEnterキー入力待ち
}