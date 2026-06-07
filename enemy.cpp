#include "enemy.h"
#include "Player.h"
#include <cstdlib>
#include <iostream>
#include "collision.h"
#include <cstring>


// 敵オブジェクトの配列（非公開変数）
static OBJECT Enemy[ENEMY_MAX];

float GetRandomSpawnInterval() {
    return 0.5f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.1f));
}

void InitEnemy() {
    for (int i = 0; i < ENEMY_MAX; i++) {
        Enemy[i].Use = false;
    }
}

OBJECT* GetEnemy() {
    return Enemy;
}

void SpawnEnemy() {
    // プレイヤーの位置に関係なくX座標を生成：
    float minX = SCREEN_LIMIT_LEFT + 10;      // 左端から10ポイント以上離れた位置
    float maxX = SCREEN_LIMIT_RIGHT - 10;     // 右端から10ポイント以上離れた位置
    // 範囲[minX, maxX]内のランダムな整数値を生成
    float spawnX = minX + rand() % static_cast<int>(maxX - minX + 1);

    // Y座標は常に画面の上端
    float spawnY = SCREEN_LIMIT_UP + 2;

    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!Enemy[i].Use) {
            Enemy[i].PositionX = spawnX;
            Enemy[i].PositionY = spawnY;
            Enemy[i].PositionXOld = Enemy[i].PositionX;
            Enemy[i].PositionYOld = Enemy[i].PositionY;
            Enemy[i].VelocityX = 0.0f;
            Enemy[i].VelocityY = 0.4f;
            Enemy[i].Width = 0.8f;
            Enemy[i].Height = 0.8f;
            Enemy[i].Use = true;
            Enemy[i].Mode = ENEMY_FALL;
            Enemy[i].AnimationFrame = 0;
            Enemy[i].AnimationTimer = 0.0f;
            break;
        }
    }
}

void UpdateEnemy(float deltaTime) {
    static float spawnTimer = 0.0f;
    static float nextSpawnInterval = 0.1f;
    spawnTimer += deltaTime;
    if (spawnTimer >= nextSpawnInterval) {
        // スポーンする敵の数をランダムに決定：1～3体
        int spawnCount = 1;
        for (int i = 0; i < spawnCount; i++) {
            SpawnEnemy();
        }
        spawnTimer = 0.0f;
        nextSpawnInterval = GetRandomSpawnInterval();
    }
    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!Enemy[i].Use)
            continue;
        Enemy[i].PositionXOld = Enemy[i].PositionX;
        Enemy[i].PositionYOld = Enemy[i].PositionY;
        if (Enemy[i].Mode == ENEMY_FALL) {
            Enemy[i].PositionX += Enemy[i].VelocityX;
            Enemy[i].PositionY += Enemy[i].VelocityY;
            if (static_cast<int>(Enemy[i].PositionX) < SCREEN_LIMIT_LEFT) {
                Enemy[i].VelocityX *= -1.0f;
                Enemy[i].PositionX = SCREEN_LIMIT_LEFT;
            }
            else if (static_cast<int>(Enemy[i].PositionX) > SCREEN_LIMIT_RIGHT) {
                Enemy[i].VelocityX *= -1.0f;
                Enemy[i].PositionX = SCREEN_LIMIT_RIGHT;
            }
            if (Enemy[i].PositionY < SCREEN_LIMIT_UP) {
                Enemy[i].VelocityY *= -1.0f;
                Enemy[i].PositionY = SCREEN_LIMIT_UP;
            }
            // 敵が下端に達したらスプラッシュを開始
            else if (Enemy[i].PositionY >= SCREEN_LIMIT_DOWN - 3) {
                //Enemy[i].Use = false;
                Enemy[i].Mode = ENEMY_SPLASH;
                Enemy[i].AnimationFrame = 0;
                Enemy[i].AnimationTimer = 0.0f;
                Enemy[i].VelocityX = 0.0f;
                Enemy[i].VelocityY = 0.0f;
            }
        }
        else if (Enemy[i].Mode == ENEMY_SPLASH) {
            Enemy[i].AnimationTimer += deltaTime;
            if (Enemy[i].AnimationTimer >= 0.1f) {
                Enemy[i].AnimationTimer = 0.0f;
                Enemy[i].AnimationFrame++;
                if (Enemy[i].AnimationFrame >= SPLASH_FRAME_COUNT) {
                    Enemy[i].Use = false;
                    continue;
                }
            }
        }
    }
}

void DrawEnemy() {
    // 古い描画方法（必要に応じて）
    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!Enemy[i].Use)
            continue;

        textcolor(BLUE); // 落下中とスプラッシュの両方に色をシアン(11)に設定

        if (Enemy[i].Mode == ENEMY_FALL) {
            gotoxy(static_cast<int>(Enemy[i].PositionX),
                static_cast<int>(Enemy[i].PositionY));
            std::cout << "|";
        }
        else if (Enemy[i].Mode == ENEMY_SPLASH) {
            int frame = Enemy[i].AnimationFrame;
            int lineCount = splashFrameLineCount[frame];
            for (int line = 0; line < lineCount; line++) {
                gotoxy(static_cast<int>(Enemy[i].PositionX),
                    static_cast<int>(Enemy[i].PositionY) + line);
                std::cout << SPLASH_FRAMES[frame][line];
            }
        }

        textcolor(WHITE); // 描画後に色を白(15)に戻す
    }
}

void DrawEnemyToBuffer(std::vector<std::string>& buffer) {
    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!Enemy[i].Use)
            continue;
        int x = static_cast<int>(Enemy[i].PositionX) - 1;
        int y = static_cast<int>(Enemy[i].PositionY) - 1;
        if (Enemy[i].Mode == ENEMY_FALL) {
            if (y >= 0 && y < static_cast<int>(buffer.size()) &&
                x >= 0 && x < static_cast<int>(buffer[0].size()))
            {
                buffer[y][x] = '|';
            }
        }
        else if (Enemy[i].Mode == ENEMY_SPLASH) {
            int frame = Enemy[i].AnimationFrame;
            int lineCount = splashFrameLineCount[frame];
            for (int line = 0; line < lineCount; line++) {
                int posY = y + line;
                if (posY < 0 || posY >= static_cast<int>(buffer.size()))
                    continue;
                const char* lineStr = SPLASH_FRAMES[frame][line];
                for (int j = 0; lineStr[j] != '\0'; j++) {
                    int posX = x + j;
                    if (posX >= 0 && posX < static_cast<int>(buffer[0].size()))
                        buffer[posY][posX] = lineStr[j];
                }
            }
        }
    }

    // バッファリング後、全ての敵をシアン色で描画する必要があります
    // これはゲームのDrawGame関数で、バッファがレンダリングされた後に行います
}

// バッファレンダリング後にすべての敵をシアン色で描画する関数を追加
void RedrawEnemiesInCyan() {
    textcolor(BLUE);
    for (int i = 0; i < ENEMY_MAX; i++) {
        if (!Enemy[i].Use)
            continue;

        if (Enemy[i].Mode == ENEMY_FALL) {
            gotoxy(static_cast<int>(Enemy[i].PositionX),
                static_cast<int>(Enemy[i].PositionY));
            std::cout << "|";
        }
        else if (Enemy[i].Mode == ENEMY_SPLASH) {
            int frame = Enemy[i].AnimationFrame;
            int lineCount = splashFrameLineCount[frame];
            for (int line = 0; line < lineCount; line++) {
                gotoxy(static_cast<int>(Enemy[i].PositionX),
                    static_cast<int>(Enemy[i].PositionY) + line);
                std::cout << SPLASH_FRAMES[frame][line];
            }
        }
    }
    textcolor(WHITE);
}

void FinalizeEnemy() {
    // 必要に応じてリソースを解放します。
}