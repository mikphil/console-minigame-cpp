#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <vector>
#include <string>
#include <cwchar>
#include "typing.h"
#include "constants.h"
#include "console_buffer.h"

using namespace std;
extern int g_score;

// using ConsoleBuffer for all screen buffer operations

// 抗議するロボットのアニメーションフレームの定義
// ロボット1（左）
vector<vector<string>> robot1FramesTyping = {
    // フレーム1（手を下げている）
    {
        "               ",
        "               ",
        "               ",
        "               ",
        "      /_/     ",
        "     (* *)     ",
        "    __)#(__    ",
        "   ( )...( )(_)",
        "   || |_| ||// ",
        ">==() | | ()/  ",
        "    _(___)_    ",
        "   [-]   [-]   "
    },
    // フレーム2（手を半分上げている）
    {
        "               ",
        "               ",
        "               ",
        "               ",
        "      /_/     ",
        "     (* *)  (_)",
        "v   __)#(__ // ",
        " ==( )...( )/  ",
        "      | |   ",
        "      |_|   ",
        "    _(___)_    ",
        "   [-]   [-]   "
    },
    // フレーム3（プラカードを持って手を完全に上げている）
    {
        " ______________  ",
        " |  ROBOTS    |  ",
        " |HAVE RIGHTS!|  ",
        " |____________|  ",
        "   || /_/ ||     ",
        "   ||(* *)||     ",
        "   ||_)#(_||    ",
        "   ( )...( )   ",
        "      | |   ",
        "      |_|   ",
        "    _(___)_    ",
        "   [-]   [-]   "
    },

    {
        "               ",
        "               ",
        "               ",
        "               ",
        "      /_/     ",
        "     (* *)  (_)",
        "v   __)#(__ // ",
        " ==( )...( )/  ",
        "      | |   ",
        "      |_|   ",
        "    _(___)_    ",
        "   [-]   [-]   "
    },

    {
        "               ",
        "               ",
        "               ",
        "               ",
        "      /_/     ",
        "     (* *)     ",
        "    __)#(__    ",
        "   ( )...( )(_)",
        "   || | | ||// ",
        ">==() |_| ()/  ",
        "    _(___)_    ",
        "   [-]   [-]   "
    }

};

// ロボット2（中央）
vector<vector<string>> robot2FramesTyping = {
    // フレーム1（手を下げている）
    {
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "            __             ",
     "        _  |@@|            ",
     "       / ) |--| __         ",
     "       ) O|----|  |   __   ",
     "      / / | }{ |( )_ / _|  ",
     "      )/  /|__/| (__O (_  ",
     "     |/  (--)(--)   |__/  ",
     "     /   _)(  )(_          ",
     "        `---''---`    ,    "
    },
    // フレーム2（手を半分上げている）
    {
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "                           ",
     "            __             ",
     "    _()    |@@|            ",
     "   (__V___ |--| __          ",
     "      |___|----|  |   __   ",
     "          | }{ |( )_ / _|  ",
     "          /|__/| (__O (_   ",
     "         (--)(--)   |__/   ",
     "         _)(  )(_          ",
     "        `---''---`         "
     },
    // フレーム3（プラカードを持って手を完全に上げている）
    {
     "     ______________        ",
     "     |    WE      |        ",
     "     |HAVE RIGHTS!|        ",
     "     |____________|        ",
     "      [_|_/                ",
     "       //                  ",
     "     _//    __             ",
     "    (_|)   |@@|            ",
     "     ( |__ |--| __         ",
     "      (o__|----|  |   __   ",
     "          | }{ |( )_ / _|  ",
     "          /|__/| (__O (_  ",
     "         (--)(--)   |__/  ",
     "         _)(  )(_          ",
     "        `---''---`         "
    }
};

// ロボット3（右）
vector<vector<string>> robot3FramesTyping = {
    // フレーム1（手を下げている）
    {
     "                               "
     "                               ",
     "            _                  ",
     "           [ ]                 ",
     "          (* *)                ",
     "           |>|                 ",
     "        __(===)__              ",
     "       ||| o=o |||             ",
     "     <]==| o=o |==[>           ",
     "      ((((=====))))            "
    },
    // フレーム2（手を半分上げている）
    {
     "                              ",
     "                              ",
     "                              ",
     "            _                 ",
     "           [ ]                ",
     "          (* *)               ",
     "    <]==)) |>| ((==[>         ",
     "        ||(===)||             ",
     "         | o=o |              ",
     "         | o=o |              ",
     "      ((((=====))))           "
    },
    // フレーム3（プラカードを持って手を完全に上げている）
    {
     "      ______________      ",
     "      |    WE      |      ",
     "      |HAVE RIGHTS!|      ",
     "      |____________|      ",
     "      ||    _    ||        ",
     "      ||   [ ]   ||        ",
     "      ||  (* *)  ||        ",
     "      ||   |>|   ||        ",
     "      ||__(===)__||      ",
     "         | o=o |           ",
     "         | o=o |            ",
     "      ((((=====))))         "
    }
};

// バッファ内の行を更新
void updateBufferTypingLine(int y, const string& text, int startX = 0, WORD attr = 15) {
    ConsoleBuffer::WriteString(startX, y, text, attr);
}

// 画面下部で抗議するロボットを描画する関数
void drawProtestingRobots(int frameIndex) {
    // 現在のアニメーションフレームを決定（0、1、または2）
    int frame = frameIndex % 3;

    // ロボットの水平方向の位置
    int robot1X = 5;
    int robot2X = 35;
    int robot3X = 60;

    // ロボットの基本位置（画面下部）
    int baseY = SCREEN_HEIGHT - (int)robot1FramesTyping[0].size() - 2;

    // ロボットの色
    WORD robot1Color = 11; // ライトブルー
    WORD robot2Color = 14; // イエロー
    WORD robot3Color = 10; // グリーン

    // 各ロボットを描画
    for (size_t i = 0; i < robot1FramesTyping[frame].size(); i++) {
        updateBufferTypingLine(baseY + i, robot1FramesTyping[frame][i], robot1X, robot1Color);
    }

    for (size_t i = 0; i < robot2FramesTyping[frame].size(); i++) {
        updateBufferTypingLine(baseY + i, robot2FramesTyping[frame][i], robot2X, robot2Color);
    }

    for (size_t i = 0; i < robot3FramesTyping[frame].size(); i++) {
        updateBufferTypingLine(baseY + i, robot3FramesTyping[frame][i], robot3X, robot3Color);
    }
}

// バッファを考慮してテキストブロックを描画する関数
void drawUI(const vector<string>& textLines, const vector<string>& userInput,
    int currentLine, int currentPos, const vector<int>& leftIndents) {

    int blockWidth = 0;
    for (size_t i = 0; i < leftIndents.size(); i++) {
        int lineWidth = leftIndents[i] + textLines[i].size();
        if (lineWidth > blockWidth)
            blockWidth = lineWidth;
    }

    int baseIndent = (SCREEN_WIDTH - blockWidth) / 2;
    int baseVerticalIndent = 5;

    for (size_t i = 0; i < textLines.size(); i++) {
        string line = string(leftIndents[i], ' ') + textLines[i];

        for (size_t j = 0; j < line.size(); j++) {
            WORD attr;

            if (i < static_cast<size_t>(currentLine)) {
                attr = 10; // 既に入力された行は緑色
            }
            else if (i == static_cast<size_t>(currentLine)) {
                if (j < leftIndents[i] + static_cast<size_t>(currentPos)) {
                    attr = 10; // 正しく入力された文字は緑色
                }
                else if (j == leftIndents[i] + static_cast<size_t>(currentPos)) {
                    attr = 14; // 次の文字は黄色
                }
                else {
                    attr = 8;  // 残りの文字はグレー
                }
            }
            else {
                attr = 8; // 今後の行はグレー
            }

            int index = (baseVerticalIndent + i) * SCREEN_WIDTH + baseIndent + j;
            if (index < screenBufferTyping.size() && j < line.size()) {
                screenBufferTyping[index].Char.AsciiChar = line[j];
                screenBufferTyping[index].Attributes = attr;
            }
        }
    }
}

void showTypingInstructions() {
    ConsoleBuffer::Clear();

    vector<string> instructions = {
        "================= タイピングゲーム =================",
        "",
        "ロボットは自分たちの権利のために戦っている！応援しよう！できるだけ速くテキストを入力してください！",
        "応援しよう！できるだけ速くテキストを入力してください！",
        "",
        "準備ができたら、Enterキーを押してスタート！"
    };

    int startY = 6;
    for (size_t i = 0; i < instructions.size(); i++) {
        updateBufferTypingLine(startY + i, instructions[i], (SCREEN_WIDTH - instructions[i].size()) / 2, 15);
    }

    ConsoleBuffer::Render();

    while (!_kbhit()) {} // キー入力を待つ
    _getch(); // ゲーム開始前にキーを読み取る
}

void typing() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    showTypingInstructions();

    vector<string> textLines = {
        "ROBOTS HAVE RIGHTS!",
        "ROBOTS HAVE RIGHTS!",
        "ROBOTS HAVE RIGHTS!"
    };

    vector<int> leftIndents = { 0, 10, 19 };
    vector<string> userInput;
    for (const string& line : textLines)
        userInput.push_back(string(line.size(), '_'));

    const int SCORE_PER_LETTER = 5;
    int score = 0;
    int currentLine = 0;
    int currentPos = 0;
    int animationFrame = 0;

    clock_t overallStart = clock();
    clock_t lastTime = clock();
    clock_t lastAnimationTime = clock();

    while (_kbhit()) _getch();

    while (currentLine < static_cast<int>(textLines.size())) {
        ConsoleBuffer::Clear();

        clock_t currentTime = clock();
        if (double(currentTime - lastAnimationTime) / CLOCKS_PER_SEC > 0.5) {
            animationFrame++;
            lastAnimationTime = currentTime;
        }

        drawUI(textLines, userInput, currentLine, currentPos, leftIndents);
        drawProtestingRobots(animationFrame);
        ConsoleBuffer::Render();

        if (_kbhit()) {
            char key = _getch();
            char expected = textLines[currentLine][currentPos];

            if (key == expected) {
                clock_t currentTime = clock();
                double dt = double(currentTime - lastTime) / CLOCKS_PER_SEC;
                lastTime = currentTime;
                double multiplier = 1.0;
                if (dt < 1.0)
                    multiplier = 1.0 + (1.0 - dt);
                int points = static_cast<int>(SCORE_PER_LETTER * multiplier);
                score += points;

                userInput[currentLine][currentPos] = expected;
                currentPos++;
                if (currentPos >= static_cast<int>(textLines[currentLine].size())) {
                    currentLine++;
                    currentPos = 0;
                    lastTime = clock();
                }
            }
        }
        Sleep(20);
    }

    clock_t overallEnd = clock();
    double totalTime = double(overallEnd - overallStart) / CLOCKS_PER_SEC;
    int bonus = static_cast<int>(5000.0 / totalTime);
    int finalScore = score + bonus;

    system("cls");
    while (_kbhit()) { _getch(); }
    ConsoleBuffer::Clear();
    drawProtestingRobots(2);

    int startRow = 8;
    string congratsText = "おめでとうございます！テキストを正確に入力しました！";
    string scoreText = "最終スコア: " + to_string(finalScore);
    string timeText = "総タイム: " + to_string(totalTime) + " 秒";
    string bonusText = "ボーナス: " + to_string(bonus);
    string exitText = "終了するにはEnterキーを押してください...";

    int centerX = (SCREEN_WIDTH - congratsText.length()) / 2;
    updateBufferTypingLine(startRow, congratsText, centerX, 15);
    updateBufferTypingLine(startRow + 1, scoreText, centerX, 15);
    updateBufferTypingLine(startRow + 2, timeText, centerX, 15);
    updateBufferTypingLine(startRow + 3, bonusText, centerX, 15);
    updateBufferTypingLine(startRow + 5, exitText, centerX, 15);

    ConsoleBuffer::Render();
    cursorInfo.dwSize = 25;
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    g_score += finalScore;

    while (_getch() != 13) {}
}