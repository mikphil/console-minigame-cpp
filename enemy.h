#pragma once

#define CONIOEX
#include "common.h"

#define ENEMY_MAX (10000)

static const int splashFrameLineCount[] = { 3, 3, 3, 3, 3, 2, 2, 2, 2 };
static const char* SPLASH_FRAMES[][5] = {
    { "       ", "       ", "       "},
    { "       .", "       ", "       "},
    { "       ", "       .", "       "},
    { "       ", "      .*.", "       "},
    { "       ", "     *.*", "       "},
    { "     *   *", "      * * "},
    { "    *     *", "     *   * "},
    { "    *     *", "       "},
    { "       ", "       "}
};
static const int SPLASH_FRAME_COUNT = 9;


// 敵関数のプロトタイプ
void InitEnemy();
void SpawnEnemy();
float GetRandomSpawnInterval();
void FinalizeEnemy();
void UpdateEnemy(float deltaTime);
void DrawEnemy(); // 古い描画方法（必要に応じて）

// 敵をスクリーンバッファに描画する新機能
#include <vector>
#include <string>
void DrawEnemyToBuffer(std::vector<std::string>& buffer);

// 敵オブジェクトの配列へのポインタを取得
OBJECT* GetEnemy();