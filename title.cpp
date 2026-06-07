//title.cpp - ASCII-only menu with three options
#include "title.h"
#include <vector>
#include <string>
#include <ctime>
#include <cmath>
#include "rankings.h"
#include "constants.h"

// Menu screen buffer
std::vector<CHAR_INFO> menuBuffer(SCREEN_WIDTH * SCREEN_HEIGHT);

// Title screen uses both dark and bright variants for selected/unselected items
// COLOR_DARKRED/GREEN/CYAN (4/2/3) = unselected; COLOR_RED/GREEN/CYAN (12/10/11) = selected
const WORD COLOR_BRIGHT_RED   = COLOR_RED;
const WORD COLOR_BRIGHT_GREEN = COLOR_GREEN;
const WORD COLOR_BRIGHT_CYAN  = COLOR_CYAN;
const WORD COLOR_UNSEL_RED    = COLOR_DARKRED;
const WORD COLOR_UNSEL_GREEN  = COLOR_DARKGREEN;
const WORD COLOR_UNSEL_CYAN   = COLOR_DARKCYAN;

// メニューオプション
const std::vector<std::string> menuOptions = {
    "Start",
    "Rankings",
    "Exit"
};

// メニュー状態変数
int selectedOption = 0;
int animationFrame = 0;
bool initialized = false;
clock_t lastTime;
clock_t lastAnimationTime; // ロボットアニメーションのタイミング用

// より小さく、よりコンパクトなASCIIタイトル "ROBOTS HAVE RIGHTS TOO!"
const std::vector<std::string> titleArt = {
"###  #### ###  #### ### #### ",
"#  # #  # #  # #  #  #  #    ",
"#  # #  # ###  #  #  #  #### ",
"###  #  # #  # #  #  #     # ",
"#  # #### #### ####  #  #### ",
"                                                                    ",
"#  #  #### #   # ####   ###  #  #### #  # ### ####   ### #### ####  #",
"#  #  #  # #   # #      #  # #  #    #  #  #  #       #  #  # #  #  #",
"####  #  #  # #  ####   #  # #  # ## ####  #  ####    #  #  # #  #  #",
"#  #  ####  # #  #      ###  #  #  # #  #  #     #    #  #  # #  #   ",
"#  #  #  #   #   ####   #  # #  #### #  #  #  ####    #  #### ####  #"
};

// メニュー用の新しいアート
const std::vector<std::string> startArt = {
    "+---------+",
    "|  Start  |",
    "+---------+"
};

const std::vector<std::string> rankingsArt = {
    "+------------+",
    "| Rankings   |",
    "+------------+"
};

const std::vector<std::string> exitArt = {
    "+------+",
    "| Exit |",
    "+------+"
};

// メニュー用のロボットフレーム（左ロボット）
const std::vector<std::vector<std::string>> leftRobotFrames = {
    // フレーム1（腕を下げた状態）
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
    // フレーム2（腕を半分上げた状態）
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
    // フレーム3（看板を持って完全に腕を上げた状態）
    {
        " _____________  ",
        " |バグじゃない|    ",
        " |   個性だ！ |     ",
        " |____________|  ",
        "   || /_/ ||     ",
        "   ||(* *)||     ",
        "   ||_)#(_||    ",
        "   ( )...( )   ",
        "      | |   ",
        "      |_|   ",
        "    _(___)_    ",
        "   [-]   [-]   "
    }
};

// メニュー用のロボットフレーム（右ロボット）
const std::vector<std::vector<std::string>> rightRobotFrames = {
    // フレーム1（腕を下げた状態）
    {
        "                              ",
        "                              ",
        "                              ",
        "            _                 ",
        "           [ ]                ",
        "          (* *)               ",
        "           |>|                ",
        "        __(===)__             ",
        "       ||| o=o |||            ",
        "     <]==| o=o |==[>          ",
        "      ((((=====))))           "
    },
    // フレーム2（腕を半分上げた状態）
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
    // フレーム3（看板を持って完全に腕を上げた状態）
    {
        "      _____________      ",
        "      |オイルよりも|       ",
        "      |自由をくれ！|      ",
        "      |___________|      ",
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

// 画面バッファを初期化する関数
void initBufferMenu() {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        menuBuffer[i].Char.AsciiChar = ' ';
        menuBuffer[i].Attributes = COLOR_WHITE;
    }
}

// バッファを画面にレンダリングする関数
void renderBufferMenu() {
    COORD bufferSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
    COORD bufferCoord = { 0, 0 };
    SMALL_RECT writeRegion = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
    WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE), menuBuffer.data(), bufferSize, bufferCoord, &writeRegion);
}

// バッファにテキストを書き込む関数
void writeString(int x, int y, const std::string& text, WORD color) {
    for (size_t i = 0; i < text.length(); i++) {
        if (x + i < SCREEN_WIDTH && y < SCREEN_HEIGHT) {
            int index = y * SCREEN_WIDTH + x + i;
            if (index < menuBuffer.size()) {
                menuBuffer[index].Char.AsciiChar = text[i];
                menuBuffer[index].Attributes = color;
            }
        }
    }
}

// 中央揃えの文字列を書き込む関数
void writeCenteredStringMenu(int y, const std::string& text, WORD color) {
    int x = (SCREEN_WIDTH - text.length()) / 2;
    writeString(x, y, text, color);
}

// タイトルを描画する
void drawTitleMenu() {
    int titleY = 1;
    for (const auto& line : titleArt) {
        writeCenteredStringMenu(titleY++, line, COLOR_BRIGHT_GREEN);
    }
}

// 抗議するロボットを描画
void drawProtestingRobots() {
    // 時間依存のアニメーションフレームを計算
    clock_t currentTime = clock();
    if (currentTime - lastAnimationTime > 500) { // 500ミリ秒ごとにフレームを変更
        animationFrame = (animationFrame + 1) % 3;
        lastAnimationTime = currentTime;
    }

    // 左ロボットの位置
    int leftRobotX = 2;
    int leftRobotY = SCREEN_HEIGHT - leftRobotFrames[0].size() - 1;

    // 右ロボットの位置
    int rightRobotX = 55;
    int rightRobotY = SCREEN_HEIGHT - leftRobotFrames[0].size() - 1;;

    // 左ロボットを描画
    for (size_t i = 0; i < leftRobotFrames[animationFrame].size(); i++) {
        writeString(leftRobotX, leftRobotY + i, leftRobotFrames[animationFrame][i], COLOR_BRIGHT_CYAN);
    }

    // 右ロボットを描画
    for (size_t i = 0; i < rightRobotFrames[animationFrame].size(); i++) {
        writeString(rightRobotX, rightRobotY + i, rightRobotFrames[animationFrame][i], COLOR_BRIGHT_CYAN);
    }
}

// メニューオプションを描画
void drawMenu() {
    // メニュー項目の位置を計算
    int menuStartY = 12; // 少し上に移動

    // 各メニューオプションを描画
    for (size_t i = 0; i < menuOptions.size(); i++) {
        // 選択に基づいて色を選択
        WORD color;
        if (i == selectedOption) {
            switch (i) {
            case 0: color = COLOR_BRIGHT_RED; break;
            case 1: color = COLOR_BRIGHT_CYAN; break;
            case 2: color = COLOR_BRIGHT_GREEN; break;
            default: color = COLOR_WHITE;
            }
        }
        else {
            switch (i) {
            case 0: color = COLOR_UNSEL_RED; break;
            case 1: color = COLOR_UNSEL_CYAN; break;
            case 2: color = COLOR_UNSEL_GREEN; break;
            default: color = COLOR_DARKGRAY;
            }
        }

        // 各オプションのASCIIアートを描画
        const std::vector<std::string>* artPtr = nullptr;
        switch (i) {
        case 0: artPtr = &startArt; break;
        case 1: artPtr = &rankingsArt; break;
        case 2: artPtr = &exitArt; break;
        }

        if (artPtr) {
            int yPos = menuStartY + i * 5; // 間隔を減らした
            for (size_t j = 0; j < artPtr->size(); j++) {
                writeCenteredStringMenu(yPos + j, (*artPtr)[j], color);
            }
        }

        // 選択インジケータを追加（選択されたオプション用）
        if (i == selectedOption) {
            std::string selector = ">";
            int selectorX = (SCREEN_WIDTH - (artPtr ? (*artPtr)[0].length() : 0)) / 2 - 2;
            int selectorY = menuStartY + i * 5 + (artPtr ? artPtr->size() : 0) / 2;
            writeString(selectorX, selectorY, selector, color);
        }
    }
}


// タイトル画面の初期化
void InitTitle() {
    // 一度だけ初期化
    if (!initialized) {
        srand(static_cast<unsigned int>(time(nullptr)));

        // カーソルを非表示
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

        lastTime = clock();
        lastAnimationTime = clock();
        animationFrame = 0;
        initialized = true;
    }

    // メニュー状態をリセット
    selectedOption = 0;

    // コンソールをクリア
    system("cls");
}

// タイトル画面の終了処理
void FinalizeTitle() {
    // クリーンアップは不要
}

void UpdateTitle() {
    // メニューナビゲーションの処理
    if (IsKeyTrigger(PPK_UP)) {
        while (_kbhit()) { _getch(); }
        selectedOption = (selectedOption - 1 + menuOptions.size()) % menuOptions.size();
    }
    else if (IsKeyTrigger(PPK_DOWN)) {
        while (_kbhit()) { _getch(); }
        selectedOption = (selectedOption + 1) % menuOptions.size();
    }

    // 選択の処理
    if (IsKeyTrigger(PPK_ENTER)) {
        switch (selectedOption) {
        case 0: // Start
            while (_kbhit()) { _getch(); }
            SetScene(SCENE_GAME);
            break;
        case 1: // Rankings
            // 余分な文字が残らないように呼び出し前にバッファをクリア
            while (_kbhit()) { _getch(); }
            ShowRankings();
            // ランキングから戻った後にキーボードバッファをクリア
            while (_kbhit()) { _getch(); }
            break;
        case 2: // Exit
            exit(0);
            break;
        }
    }
}
// タイトル画面のレンダリング
void DrawTitle() {
    // バッファをクリア
    initBufferMenu();

    // タイトルを描画
    drawTitleMenu();

    // 下部で抗議するロボットを描画
    drawProtestingRobots();

    // メニューオプションを描画
    drawMenu();

    // バッファを画面にレンダリング
    renderBufferMenu();
}