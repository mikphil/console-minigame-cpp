// collision.cpp

#include "collision.h"
#include "Player.h"
#include "field.h"
#include "enemy.h"
#include <iostream>

// グローバル変数（スコア用）
float margin = 2.0f;
int gamescore = 0;

//-------------------------------------------------
// 弾と敵の衝突判定関数
//-------------------------------------------------
bool CollisionBulletEnemy(OBJECT* bullet)
{
    if (bullet->Use == true)
    {
        // 弾の左上角の座標を計算
        float L1x = bullet->PositionX - (bullet->Width / 2);
        float L1y = bullet->PositionY - (bullet->Height / 2);

        // 敵の配列を取得
        OBJECT* enemy = GetEnemy();
        for (int i = 0; i < ENEMY_MAX; i++)
        {
            if (enemy[i].Use == true)
            {
                // 敵の左上角の座標を計算
                float L2x = enemy[i].PositionX - (enemy[i].Width / 2);
                float L2y = enemy[i].PositionY - (enemy[i].Height / 2);
                bool ret = CollisionBoxBox(L1x, L1y, bullet->Width, bullet->Height,
                    L2x, L2y, enemy[i].Width, enemy[i].Height);
                if (ret == true)
                {
                    // 敵を削除（エフェクトや音を追加することも可能）
                    enemy[i].Use = false;
                    gotoxy(enemy[i].PositionXOld, enemy[i].PositionYOld);
                    std::cout << " ";

                    // 弾を削除
                    bullet->Use = false;
                    gotoxy(bullet->PositionXOld, bullet->PositionYOld);
                    std::cout << " ";
                    return true;
                }
            }
        }
    }
    return false;
}

//-------------------------------------------------
// プレイヤーとフィールドの衝突判定関数
//-------------------------------------------------
bool CollisionPlayerField(float px, float py)
{
    OBJECT* player = GetPlayer();
    OBJECT* field = GetField();
    if (player->Use == true)
    {
        for (int i = 0; i < FIELD_MAX; i++)
        {
            if (field[i].Use == true)
            {
                float Lx = field[i].PositionX;
                float Ly = field[i].PositionY;
                float Sx = field[i].Width;
                float Sy = field[i].Height;
                bool ret = CollisionPointBox(px, py, Lx, Ly, Sx, Sy);
                if (ret == true)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

//-------------------------------------------------
// 点と四角形の衝突判定関数
//-------------------------------------------------
bool CollisionPointBox(float Px, float Py, float Lx, float Ly, float Sx, float Sy)
{
    float Rx = Lx + Sx;
    float Ry = Ly + Sy;
    if ((Px >= Lx) && (Px <= Rx) && (Py >= Ly) && (Py <= Ry))
    {
        return true;
    }
    return false;
}

//-------------------------------------------------
// 四角形同士の衝突判定関数
//-------------------------------------------------
bool CollisionBoxBox(float L1x, float L1y, float S1x, float S1y,
    float L2x, float L2y, float S2x, float S2y)
{
    float R1x = L1x + S1x;
    float R1y = L1y + S1y;
    float R2x = L2x + S2x;
    float R2y = L2y + S2y;

    if ((R1x < L2x) || (L1x > R2x) || (L2y > R1y) || (R2y < L1y))
    {
        return false; // 交差していない
    }
    return true;
}

//-------------------------------------------------
// プレイヤーと敵の衝突判定関数（修正版）
//-------------------------------------------------
bool CollisionPlayerEnemy() {
    OBJECT* player = GetPlayer();
    OBJECT* enemy = GetEnemy();

    // プレイヤーの位置をASCIIアートの左上角と仮定
    float playerLeft = player->PositionX - margin;
    float playerTop = player->PositionY - margin;
    float playerWidth = player->Width + 2 * margin;
    float playerHeight = player->Height + 2 * margin;

    for (int i = 0; i < ENEMY_MAX; i++) {
        if (enemy[i].Use && enemy[i].Mode == ENEMY_FALL) {  // 落下状態のアクティブな敵のみ処理
            float enemyLeft = enemy[i].PositionX;
            float enemyTop = enemy[i].PositionY;
            bool collided = CollisionBoxBox(
                playerLeft, playerTop, player->Width, player->Height,
                enemyLeft, enemyTop, enemy[i].Width, enemy[i].Height
            );
            if (collided) {
                // スコアを追加（例：100点）
                gamescore += 10;
                // 敵を削除する代わりにスプラッシュアニメーションを開始
                enemy[i].Mode = ENEMY_SPLASH;
                enemy[i].AnimationFrame = 0;
                enemy[i].AnimationTimer = 0.0f;
                enemy[i].VelocityX = 0.0f;
                enemy[i].VelocityY = 0.0f;
                return true;
            }
        }
    }
    return false;
}

//-------------------------------------------------
// 敵とフィールドの衝突判定関数
//-------------------------------------------------
bool CollisionEnemyField(OBJECT* enemy) {
    OBJECT* fieldArr = GetField();
    for (int i = 0; i < FIELD_MAX; i++) {
        if (fieldArr[i].Use) {
            float enemyLeft = enemy->PositionX - (enemy->Width / 2);
            float enemyTop = enemy->PositionY - (enemy->Height / 2);
            if (CollisionBoxBox(enemyLeft, enemyTop, enemy->Width, enemy->Height,
                fieldArr[i].PositionX, fieldArr[i].PositionY,
                fieldArr[i].Width, fieldArr[i].Height)) {
                return true;
            }
        }
    }
    return false;
}