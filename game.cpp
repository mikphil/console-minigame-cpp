// game.cpp

#include<iostream>
#include "game.h"
#include "Player.h"
#include "enemy.h"
#include "bullet.h"
#include "field.h"
#include "collision.h"
#include "conioex.h"
#include "constants.h"
#include <vector>
#include <string>
#include <iostream>

static float elapsedTime = 0.0f;
float remainingTime = 20.0f; // 20秒
extern int g_score;

// カニのアニメーション状態
static bool animationFrame = false;
static float lastPositionX = 0;
static float lastPositionY = 0;

// 主要なスクリーンバッファ - 文字列のベクトル (80x25)
std::vector<std::string> screenBuffer(SCREEN_HEIGHT, std::string(SCREEN_WIDTH, ' '));
// 静的背景用バッファ（地面、側面バリアなし）
std::vector<std::string> staticBackground(SCREEN_HEIGHT, std::string(SCREEN_WIDTH, ' '));

void BuildStaticBackground() {
    // 静的背景バッファをゼロにします
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        staticBackground[i].assign(SCREEN_WIDTH, ' ');
    }

    // 元の文字列としての雲のASCIIアート
    std::vector<std::string> clouds = {
        "   __   _",
        " _(  )_( )_",
        "(_   _    _)",
        "  (_) (__)"
    };

    int cloudStartRow = 1;    // 雲が始まる行

    // 各雲の行について、元のテンプレートを繰り返して幅全体を満たす拡張行を作成
    for (size_t i = 0; i < clouds.size(); i++) {
        std::string line = clouds[i];
        std::string extended;
        // 必要な長さに達するまで行を繰り返す
        while (extended.size() < static_cast<size_t>(SCREEN_WIDTH)) {
            extended += line;
        }
        // 画面の正確な幅にトリミング
        extended = extended.substr(0, SCREEN_WIDTH);
        // 結果の行を静的背景に書き込む
        if (cloudStartRow + i < SCREEN_HEIGHT)
            staticBackground[cloudStartRow + i] = extended;
    }

    // 地面を描画。
    int groundRow = SCREEN_LIMIT_DOWN - SCREEN_LIMIT_UP;
    for (int x = SCREEN_LIMIT_LEFT; x <= SCREEN_LIMIT_RIGHT; x++) {
        int col = x - SCREEN_LIMIT_LEFT;
        if (col >= 0 && col < SCREEN_WIDTH && groundRow >= 0 && groundRow < SCREEN_HEIGHT)
            staticBackground[groundRow][col] = '=';
    }
}

void ClearBuffer() {
    // 静的背景を主要バッファにコピー
    screenBuffer = staticBackground;
}

void RenderBuffer() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = { 0, 0 };
    SetConsoleCursorPosition(hConsole, coord);
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        std::cout << screenBuffer[i];
        if (i < SCREEN_HEIGHT - 1)
            std::cout << "\r\n";
    }
    std::cout.flush();
}

void DrawPlayerToBuffer() {
    OBJECT* player = GetPlayer();
    int startX = static_cast<int>(player->PositionX) - SCREEN_LIMIT_LEFT;
    int startY = static_cast<int>(player->PositionY) - SCREEN_LIMIT_UP;

    // アニメーションを更新するために位置が変わったかチェック
    if (player->PositionX != lastPositionX || player->PositionY != lastPositionY) {
        animationFrame = !animationFrame;  // アニメーションフレームを切り替え
        lastPositionX = player->PositionX;
        lastPositionY = player->PositionY;
    }

    // アニメーション用の異なる足パターン
    std::string legPattern = animationFrame ? "///    ＼＼＼" : "|||    |||";

    std::vector<std::string> playerArt = {
        " [＼|]  □   □  [|/]",
        "   ＼  ___＼_/__  /",
        "     ＼|   口   |/",
        "       |________|",
        "       " + legPattern
    };

    for (size_t i = 0; i < playerArt.size(); i++) {
        int row = startY + static_cast<int>(i);
        if (row < 0 || row >= SCREEN_HEIGHT)
            continue;
        for (size_t j = 0; j < playerArt[i].length(); j++) {
            int col = startX + static_cast<int>(j);
            if (col < 0 || col >= SCREEN_WIDTH)
                continue;
            screenBuffer[row][col] = playerArt[i][j];
        }
    }
}

void DrawBulletToBuffer() {
    // 必要に応じて弾の描画を実装します。
}

void DrawGame() {
    ClearBuffer();  // 背景をコピー
    DrawEnemyToBuffer(screenBuffer);
    DrawPlayerToBuffer();
    DrawBulletToBuffer();

    // 画面上部中央にスコアを表示
    std::string scoreText = "Score: " + std::to_string(gamescore);
    int startPos = (screenBuffer[0].size() - scoreText.size()) / 2;
    if (startPos < 0) startPos = 0;
    screenBuffer[0].replace(startPos, scoreText.size(), scoreText);

    // 右上隅にタイマーのカウントダウンを表示
    std::string timerText = "Time: " + std::to_string(static_cast<int>(remainingTime));
    int marginRight = 2;  // 右端からのマージン
    int timerStartPos = screenBuffer[0].size() - timerText.size() - marginRight;
    if (timerStartPos < 0) timerStartPos = 0;
    screenBuffer[0].replace(timerStartPos, timerText.size(), timerText);



    RenderBuffer();

    // バッファのレンダリング後、暗い灰色の地面を描画
    gotoxy(SCREEN_LIMIT_LEFT, SCREEN_LIMIT_DOWN);
    for (int x = SCREEN_LIMIT_LEFT; x <= SCREEN_LIMIT_RIGHT; x++) {
        std::cout << "=";
    }

    // すべての敵をシアン色で描画 - game.cpp内で直接
    // シアン（LIGHTCYAN）の数値値11（または CYAN の3）を使用
    textcolor(11); // LIGHTCYAN - より明るい青緑色

    // 敵オブジェクトを取得
    OBJECT* enemies = GetEnemy();
    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!enemies[i].Use)
            continue;

        if (enemies[i].Mode == ENEMY_FALL) {
            // 落下する水滴を描画
            gotoxy(static_cast<int>(enemies[i].PositionX),
                static_cast<int>(enemies[i].PositionY));
            std::cout << "|";
        }
        else if (enemies[i].Mode == ENEMY_SPLASH) {
            // スプラッシュアニメーションを描画
            int frame = enemies[i].AnimationFrame;
            // 外部で定義済みと仮定：
            int lineCount = splashFrameLineCount[frame];
            for (int line = 0; line < lineCount; line++) {
                gotoxy(static_cast<int>(enemies[i].PositionX),
                    static_cast<int>(enemies[i].PositionY) + line);
                std::cout << SPLASH_FRAMES[frame][line];
            }
        }
    }

    // カニをLIGHTRED色で描画
    OBJECT* player = GetPlayer();
    int crabX = static_cast<int>(player->PositionX);
    int crabY = static_cast<int>(player->PositionY);

    // 色をLIGHTRED（数値値12）に設定
    textcolor(12); // LIGHTRED

    // アニメーション用の異なる足パターン
    std::string legPattern = animationFrame ? "///    ＼＼" : "|||    |||";

    // カニを直接再描画
    gotoxy(crabX, crabY);     std::cout << " [＼|]  □   □  [|/]";
    gotoxy(crabX, crabY + 1);   std::cout << "   ＼  ___＼_/__  /";
    gotoxy(crabX, crabY + 2);   std::cout << "     ＼|   口   |/";
    gotoxy(crabX, crabY + 3);   std::cout << "       |________|";
    gotoxy(crabX, crabY + 4);   std::cout << "       " << legPattern;

    // 色を白に戻す
    textcolor(15); // WHITE

    gotoxy(30, 13);
}

float inputDelay = 0.5f; // 入力遅延のリセット

void InitGame() {
    gamescore = 0;
    InitPlayer();
    InitEnemy();
    InitBullet();
    InitField();
    BuildStaticBackground();

    // アニメーション変数の初期化
    OBJECT* player = GetPlayer();
    lastPositionX = player->PositionX;
    lastPositionY = player->PositionY;
    animationFrame = false;

    // 必要に応じてキーボードバッファをクリア：
    while (_kbhit()) { _getch(); }
}
void FinalizeGame() {
    g_score += gamescore;
    gamescore = 0;
    FinalizePlayer();
    FinalizeEnemy();
    FinalizeBullet();
    FinalizeField();
}

void UpdateGame() {
    float deltaTime = 1.0f / 60.0f;
    UpdatePlayer();
    UpdateEnemy(deltaTime);
    UpdateBullet();
    UpdateField();
    CollisionPlayerEnemy();

    // ゲームタイマーを更新
    remainingTime -= deltaTime;
    if (remainingTime < 0) {
        remainingTime = 0;
        SetScene(SCENE_ARROWS);
    }

    // 遅延経過後のみENTERの押下を処理
    if (inputDelay > 0) {
        inputDelay -= deltaTime;
    }
    else if (IsKeyRelease(PPK_ENTER)) {
        SetScene(SCENE_RESULT);
    }

}