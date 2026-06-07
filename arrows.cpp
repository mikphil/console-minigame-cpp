#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "arrows.h"
#include "constants.h"

extern int g_score;

using namespace std;

const double GAME_DURATION = 20.0;
const double START_DELAY = 7.0;

// Arrow key aliases for readability
const int ARROW_UP    = KEY_UP;
const int ARROW_DOWN  = KEY_DOWN;
const int ARROW_LEFT  = KEY_LEFT;
const int ARROW_RIGHT = KEY_RIGHT;

// 矢印情報を格納する構造体
struct ArrowInfo {
    int direction;  // 0 - 上, 1 - 右, 2 - 下, 3 - 左
    bool isRed;     // true - 赤, false - 白
    bool pressed;   // 押されたかどうか
};

// 画面バッファ：各要素は文字とその属性に対応
vector<CHAR_INFO> screenBuffer;

// ロボット1のアニメーションフレーム（頭、腕、脚が動く4フレーム）
vector<vector<string>> robot1Frames = {
    // フレーム1（初期位置）
    {
        "     ,     ,",
        "    (|____/)",
        "     (_oo_)",
        "       (O)",
        "     __||__    |)",
        "  []/______|[] /",
        "  / |______/ |/",
        " /    /__|",
        "(|   /____|",
        "   //    ||",
        "  //      ||"
    },
    // フレーム2（左腕上げ、右腕下げ）
    {
        "       ,   ,",
        "      (|__/)",
        "       (_o_)",
        "        (O)/",
        "      __||    |",
        "   []/____|[] /",
        "   / |____/ |/",
        "  /    /__|",
        " (|   /____|",
        "  //        ",
        " //         "
    },
    // フレーム3（両腕上げ）
    {
        "     ,     ,",
        "    (|____/)",
        "     (_oo_)",
        " |     (O)   /",
        "   | __||__/",
        "  []/______|[] ",
        "  / |______/ |",
        " /    /__|",
        "(|   /____|",
        "    ||  ||",
        "    ||  ||"
    },
    // フレーム4（右腕上げ、左腕下げ）
    {
        " ,   ,       ",
        " (|__/)      ",
        " (_o_)       ",
        " | (O)        ",
        " |||__      ",
        " []/__|[]   /",
        " |/ |___|  /",
        "    /__|   |",
        "   /____|   )",
        "        ||  ",
        "         || "
    }
};

// ロボット2のアニメーションフレーム（アニメーションがずれている）
vector<vector<string>> robot2Frames = {
    // ロボット1のフレーム3から始まる
    {
        "     ,     ,",
        "    (|____/)",
        "     (_oo_)",
        " |   (O)   /",
        "   |__||__/",
        "  []/______|[] ",
        "  / |______/ |",
        " /    /__|",
        "(|   /____|",
        "    ||  ||",
        "    ||  ||"
    },
    // ロボット1のフレーム4
    {
        " ,   ,       ",
        " (|__/)      ",
        " (_o_)       ",
        "| (O)        ",
        " |||__      ",
        " []/__|[]   /",
        " |/ |___|  /",
        "    /__|   |",
        "   /____|   )",
        "        ||  ",
        "         || "
    },
    // ロボット1のフレーム1
    {
        "     ,     ,",
        "    (|____/)",
        "     (_oo_)",
        "       (O)",
        "     __||__    |)",
        "  []/______|[] /",
        "  / |______/ |/",
        " /    /__|",
        "(|   /____|",
        "   //    ||",
        "  //      ||"
    },
    // ロボット1のフレーム2
    {
        "       ,   ,",
        "      (|__/)",
        "       (_o_)",
        "        (O)/",
        "      __||    |",
        "   []/____|[] /",
        "   / |____/ |/",
        "  /    /__|",
        " (|   /____|",
        "  //        ",
        " //         "
    }
};

// すべての方向の縮小矢印
vector<string> smallUpArrow = {
    "         ",
    "    ^    ",
    "   ^^^   ",
    "  ^^^^^  ",
    " ^^^^^^^ ",
    "^^^^^^^^^",
    "         "
};

vector<string> smallRightArrow = {
    "  >      ",
    "  > >    ",
    "  > > >  ",
    "  > > > >",
    "  > > >  ",
    "  > >    ",
    "  >      "
};

vector<string> smallDownArrow = {
    "          ",
    "vvvvvvvvvv",
    " vvvvvvvv ",
    "   vvvvv  ",
    "    vvv   ",
    "     v    "
    "          ",
};

vector<string> smallLeftArrow = {
    "      <  ",
    "    < <  ",
    "  < < <  ",
    "< < < <  ",
    "  < < <  ",
    "    < <  ",
    "      <  "
};

// バッファの初期化：空白で埋める
void initBuffer() {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        screenBuffer[i].Char.AsciiChar = ' ';
        screenBuffer[i].Attributes = 15; // 白テキスト
    }
}

// 画面揺れ効果
void renderBufferWithShake(bool shake) {
    // バッファサイズが偶数かチェック
    if (screenBuffer.size() % 2 != 0) {
        // 偶数にするために要素を1つ追加
        screenBuffer.resize(screenBuffer.size() + 1);
        screenBuffer.back().Char.AsciiChar = ' ';
        screenBuffer.back().Attributes = 15;
    }
    COORD bufferSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
    COORD bufferCoord = { 0, 0 };

    if (shake) {
        // 揺れ効果のためのランダムなオフセット
        bufferCoord.X = (rand() % 3) - 1; // -1から1まで
        bufferCoord.Y = (rand() % 3) - 1; // -1から1まで
    }

    SMALL_RECT writeRegion = {
        (SHORT)bufferCoord.X,
        (SHORT)bufferCoord.Y,
        (SHORT)(SCREEN_WIDTH - 1 + bufferCoord.X),
        (SHORT)(SCREEN_HEIGHT - 1 + bufferCoord.Y)
    };

    WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE), screenBuffer.data(), bufferSize, { 0, 0 }, &writeRegion);
}

// 色反転効果（ネガティブ）
void renderBufferInverted() {
    // バッファサイズが偶数かチェック
    if (screenBuffer.size() % 2 != 0) {
        // 偶数にするために要素を1つ追加
        screenBuffer.resize(screenBuffer.size() + 1);
        screenBuffer.back().Char.AsciiChar = ' ';
        screenBuffer.back().Attributes = 15;
    }
    // まずバッファ内の色を反転
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        // 色属性を反転（背景と文字色を入れ替え）
        WORD foreground = screenBuffer[i].Attributes & 0x0F;
        WORD background = (screenBuffer[i].Attributes & 0xF0) >> 4;
        screenBuffer[i].Attributes = (foreground << 4) | background;
    }

    // バッファを描画
    COORD bufferSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
    COORD bufferCoord = { 0, 0 };
    SMALL_RECT writeRegion = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
    WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE), screenBuffer.data(), bufferSize, bufferCoord, &writeRegion);

    // 少し待機
    Sleep(300);

    // 通常の色に戻す
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        WORD foreground = screenBuffer[i].Attributes & 0x0F;
        WORD background = (screenBuffer[i].Attributes & 0xF0) >> 4;
        screenBuffer[i].Attributes = (foreground << 4) | background;
    }
}

// 揺れなしの標準レンダリング
void renderBuffer() {
    // バッファサイズが偶数かチェック
    if (screenBuffer.size() % 2 != 0) {
        // 偶数にするために要素を1つ追加
        screenBuffer.resize(screenBuffer.size() + 1);
        screenBuffer.back().Char.AsciiChar = ' ';
        screenBuffer.back().Attributes = 15;
    }
    renderBufferWithShake(false);
}

// バッファ全体をクリア
void clearBuffer() {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        screenBuffer[i].Char.AsciiChar = ' ';
        screenBuffer[i].Attributes = 15;
    }
}

// バッファ内の行を更新（幅areaWidthの領域内で中央揃え）
void updateBufferLine(int y, const string& text, int areaWidth = 60, WORD attr = 15) {
    int startCol = (SCREEN_WIDTH - areaWidth) / 2;
    int padding = max(0, (areaWidth - (int)text.size()) / 2);
    int rowIndex = y;
    // 領域をクリアするためのスペース書き込み
    for (int col = 0; col < areaWidth; col++) {
        int index = rowIndex * SCREEN_WIDTH + startCol + col;
        if (index < screenBuffer.size()) {
            screenBuffer[index].Char.AsciiChar = ' ';
            screenBuffer[index].Attributes = attr;
        }
    }
    // テキストを中央揃えで書き込み
    for (int i = 0; i < text.size() && i < areaWidth; i++) {
        int index = rowIndex * SCREEN_WIDTH + startCol + padding + i;
        if (index < screenBuffer.size()) {
            screenBuffer[index].Char.AsciiChar = text[i];
            screenBuffer[index].Attributes = attr;
        }
    }
}

// バッファに文字列を直接書き込む関数（中央揃えなし）
void writeBufferLine(int y, const string& text, WORD attr = 15) {
    for (size_t i = 0; i < text.size() && i < SCREEN_WIDTH; i++) {
        int index = y * SCREEN_WIDTH + i;
        if (index < screenBuffer.size()) {
            screenBuffer[index].Char.AsciiChar = text[i];
            screenBuffer[index].Attributes = attr;
        }
    }
}

// 数値を文字列に変換
string doubleToString(double number) {
    ostringstream ss;
    ss.precision(1);
    ss << fixed << number;
    return ss.str();
}

// "LET'S DANCE"のスタイライズされたタイトルを描画する関数
void drawStylizedTitle() {
    vector<string> titleArt = {
        "####################################################################################",
        "# *       *______ _______ *  *_____      ______  _______ _______ _______ _______ _ #",
        "#(_)     (_______|_______| )/ _____)    (______)(_______|_______|_______|_______) |#",
        "# *       *____      *    ＼( (*___       *     * _______ *     * *       *____  | |#",
        "#| |     |  ___)    | |     ＼____＼    | |   | |  ___  | |   | | |     |  ___) |_|#",
        "#| |_____| |_____   | |     _____) )    | |__/ /| |   | | |   | | |_____| |_____ _ #",
        "#|_______)_______)  |_|    (______/     |_____/ |_|   |_|_|   |_|＼______)_______)_|#",
        "####################################################################################"
    };

    // タイトルを直接描画、中央揃えなし
    for (size_t i = 0; i < titleArt.size(); i++) {
        writeBufferLine(i, titleArt[i], 6); // 6 = 茶色/オレンジ色
    }
}

// 右ロボットのためのラッピング効果付き修正ロボット描画
void drawRobotWithWrapping(int x, int y, const vector<string>& robotFrame, WORD attr = 15, bool doWrapping = false) {
    for (size_t i = 0; i < robotFrame.size(); i++) {
        for (size_t j = 0; j < robotFrame[i].length(); j++) {
            int posX = x + j;

            // ラッピングが必要で座標が画面外の場合
            if (doWrapping && posX >= SCREEN_WIDTH) {
                posX = posX - SCREEN_WIDTH; // 左端に移動
            }

            // 座標が画面内かチェック
            if (posX >= 0 && posX < SCREEN_WIDTH) {
                int index = (y + i) * SCREEN_WIDTH + posX;
                if (index < screenBuffer.size() && index >= 0) {
                    screenBuffer[index].Char.AsciiChar = robotFrame[i][j];
                    screenBuffer[index].Attributes = attr;
                }
            }
        }
    }
}

// 指定された色で1つの矢印をバッファに描画する関数
void drawArrow(int startX, int startY, int direction, WORD attr) {
    vector<string>* arrowTemplate;

    // 方向に応じて矢印テンプレートを選択
    switch (direction) {
    case 0: // 上
        arrowTemplate = &smallUpArrow;
        break;
    case 1: // 右
        arrowTemplate = &smallRightArrow;
        break;
    case 2: // 下
        arrowTemplate = &smallDownArrow;
        break;
    case 3: // 左
        arrowTemplate = &smallLeftArrow;
        break;
    default:
        return; // 無効な方向
    }

    for (size_t y = 0; y < arrowTemplate->size(); y++) {
        for (size_t x = 0; x < (*arrowTemplate)[y].length(); x++) {
            int bufferIndex = (startY + y) * SCREEN_WIDTH + (startX + x);
            if (bufferIndex < screenBuffer.size()) {
                screenBuffer[bufferIndex].Char.AsciiChar = (*arrowTemplate)[y][x];
                screenBuffer[bufferIndex].Attributes = attr;
            }
        }
    }
}

// 押された矢印を考慮した矢印シーケンスの描画（デフォルトは白、押された後は緑）
void drawArrowSequence(int startY, const vector<ArrowInfo>& arrows) {
    int arrowWidth = 9; // 縮小矢印の幅（少し余裕を持たせる）
    int spacing = 2;    // 矢印間のスペース
    int totalWidth = arrowWidth * arrows.size() + spacing * (arrows.size() - 1);
    int startX = (SCREEN_WIDTH - totalWidth) / 2;

    for (size_t i = 0; i < arrows.size(); i++) {
        // 矢印の色を選択：
        // - 赤い矢印は常に赤
        // - 押された矢印は緑になる
        // - 押されていない矢印は白のまま
        WORD attr;
        if (arrows[i].isRed) {
            attr = COLOR_RED;
        }
        else if (arrows[i].pressed) {
            attr = COLOR_GREEN;
        }
        else {
            attr = COLOR_WHITE;
        }

        // 矢印を描画
        drawArrow(startX + i * (arrowWidth + spacing), startY, arrows[i].direction, attr);
    }
}

// 画面揺れ効果
void shakeScreen(int duration) {
    for (int i = 0; i < duration; i++) {
        renderBufferWithShake(true);
        Sleep(30); // より速い揺れのために時間を短縮
    }
    // 画面を元の位置に戻す
    renderBuffer();
}

// ランダムな矢印シーケンスを生成する関数
vector<ArrowInfo> generateArrowSequence(int count) {
    vector<ArrowInfo> sequence;

    for (int i = 0; i < count; i++) {
        ArrowInfo arrow;
        arrow.direction = rand() % 4; // 0-上, 1-右, 2-下, 3-左
        arrow.isRed = (rand() % 5) == 0; // 赤い矢印になる確率20%
        arrow.pressed = false;
        sequence.push_back(arrow);
    }

    return sequence;
}

// 指定されたインデックスから次の白い矢印のインデックスを検索する関数
int findNextWhiteArrow(const vector<ArrowInfo>& sequence, int startIndex) {
    for (int i = startIndex; i < sequence.size(); i++) {
        if (!sequence[i].isRed) {
            return i;
        }
    }
    return -1; // 白い矢印が見つからない
}

// キー押下をチェックする関数
bool checkKeyPress(int direction, int keyCode) {
    // 矢印の方向とキーコードを照合
    switch (direction) {
    case 0: // 上
        return keyCode == ARROW_UP;
    case 1: // 右
        return keyCode == ARROW_RIGHT;
    case 2: // 下
        return keyCode == ARROW_DOWN;
    case 3: // 左
        return keyCode == ARROW_LEFT;
    default:
        return false;
    }
}

void cleanupArrows() {
    // 画面バッファのクリア
    screenBuffer.clear();

    // コンソール状態のリセット
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 15); // テキスト色のリセット

    // 画面クリア
    system("cls"); // または独自の画面クリア関数を使用

    // その他のリソースのリセット
    while (_kbhit()) { _getch(); } // キーボードバッファのクリア
}


void arrows() {
    setlocale(LC_ALL, "");
    srand(time(0));

    // 偶数サイズのバッファを初期化
    int bufferSize = SCREEN_WIDTH * SCREEN_HEIGHT;
    if (bufferSize % 2 != 0) bufferSize++;
    screenBuffer.resize(bufferSize);

    initBuffer();    initBuffer();

    int score = 0;
    double startTime = 0;

    // 最初の矢印シーケンスを生成
    vector<ArrowInfo> currentSequence = generateArrowSequence(5);
    int currentArrowIndex = 0; // シーケンス内の現在位置を追跡するインデックス
    int expectedArrowIndex = 0; // プレイヤーが押すべき矢印のインデックス（赤をスキップして）

    int animationFrame = 0; // ロボットのアニメーション現在フレーム
    int animationCounter = 0; // ロボットのアニメーションを遅くするためのカウンター
    bool sequenceCompleted = false; // シーケンス完了フラグ
    bool wrongArrowPressed = false; // 間違った矢印が押されたフラグ

    // 最初の白い矢印を見つける（シーケンスの最初が赤の場合）
    expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
    if (expectedArrowIndex == -1) {
        // すべての矢印が赤の場合、新しいシーケンスを生成
        currentSequence = generateArrowSequence(5);
        expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
    }

    // ゲーム開始前のカウントダウン
    for (int i = static_cast<int>(START_DELAY); i > 0; i--) {
        clearBuffer();
        updateBufferLine(8, "ゲーム開始まで");
        updateBufferLine(10, to_string(i));
        updateBufferLine(12, "→ ↑ ← ↓ キーでボットと一緒にダンス！赤い矢印を避けて！");
        renderBuffer();
        Sleep(1000);
    }

    clearBuffer();
    startTime = clock() / (double)CLOCKS_PER_SEC;

    // メインゲームループ
    while (true) {
        double elapsedTime = (clock() / (double)CLOCKS_PER_SEC) - startTime;
        double remainingTime = max(0.0, GAME_DURATION - elapsedTime);

        // シーケンス完了条件をチェック
        if (sequenceCompleted) {
            // 色反転効果（ネガティブ）
            renderBufferInverted();

            // 新しいシーケンスを準備
            currentSequence = generateArrowSequence(5);
            currentArrowIndex = 0;

            // 新しいシーケンスの最初の白い矢印を見つける
            expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
            if (expectedArrowIndex == -1) {
                // すべての矢印が赤の場合、新しいシーケンスを生成
                currentSequence = generateArrowSequence(5);
                expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
            }

            sequenceCompleted = false;
        }

        // 間違った矢印が押された場合
        if (wrongArrowPressed) {
            // 画面揺れ効果
            shakeScreen(8);

            // スコア減算
            score -= 20;
            if (score < 0) score = 0;

            // 新しいシーケンスを準備
            currentSequence = generateArrowSequence(5);
            currentArrowIndex = 0;

            // 新しいシーケンスの最初の白い矢印を見つける
            expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
            if (expectedArrowIndex == -1) {
                // すべての矢印が赤の場合、新しいシーケンスを生成
                currentSequence = generateArrowSequence(5);
                expectedArrowIndex = findNextWhiteArrow(currentSequence, 0);
            }

            wrongArrowPressed = false;
        }

        clearBuffer();
        // スタイライズされたタイトルを描画
        drawStylizedTitle();

        // スコアと時間の情報を画面下部に表示
        updateBufferLine(22, "Score: " + to_string(score));
        updateBufferLine(24, "Time left: " + doubleToString(remainingTime) + " 秒間");

        // 指示を追加
        updateBufferLine(8, "矢印キーでロボットと一緒にダンス！赤い矢印を避けて！");

        // 矢印の描画
        drawArrowSequence(11, currentSequence);

        // ロボットのアニメーションフレームを更新
        if (++animationCounter >= 3) {
            animationCounter = 0;
            if (++animationFrame >= robot1Frames.size()) {
                animationFrame = 0;
            }
        }

        // 踊るロボットの描画
        drawRobotWithWrapping(1, 14, robot1Frames[animationFrame], 14, false);
        drawRobotWithWrapping(SCREEN_WIDTH - 12, 14, robot2Frames[animationFrame], 11, true);

        renderBuffer();

        // 入力チェック
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 224) { // 矢印キー
                ch = _getch();

                // 押されたキーが期待される矢印と一致するかチェック
                if (expectedArrowIndex >= 0 && expectedArrowIndex < currentSequence.size()) {
                    const ArrowInfo& expectedArrow = currentSequence[expectedArrowIndex];

                    if (checkKeyPress(expectedArrow.direction, ch)) {
                        // 正しい矢印が押された
                        // 矢印を押されたとマーク
                        currentSequence[expectedArrowIndex].pressed = true;

                        // インデックスを更新
                        currentArrowIndex = expectedArrowIndex + 1;

                        // 次の白い矢印を見つける
                        expectedArrowIndex = findNextWhiteArrow(currentSequence, currentArrowIndex);

                        // 白い矢印がなければシーケンス完了
                        if (expectedArrowIndex == -1) {
                            // スコア加算
                            score += 10;
                            // シーケンス完了フラグをセット
                            sequenceCompleted = true;
                        }
                    }
                    else {
                        // 間違った矢印が押された
                        wrongArrowPressed = true;
                    }
                }
                else {
                    // 期待される矢印がないか、シーケンス外のものを押した
                    wrongArrowPressed = true;
                }
            }
        }

        Sleep(30); // より速い応答のために遅延を減らす
        if (remainingTime <= 0.0) break;
    }

    clearBuffer();
    updateBufferLine(10, "ラウンド終了！");
    updateBufferLine(12, "最終スコア:" + to_string(score));
    updateBufferLine(14, "終了するにはEnterキーで次へ...");
    renderBuffer();

    g_score += score;

    while (_getch() != 13) {}

    while (_kbhit()) { _getch(); }

    cleanupArrows();
}


