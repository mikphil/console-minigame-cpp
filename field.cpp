#include "field.h"
#include <iostream>

// フィールドオブジェクトの配列
OBJECT field[FIELD_MAX];

// フィールド設定テーブル
// 形式：{ x, y, width, height, type }
float MapData[][5] =
{
    // 下部の水平な「地面」
    {SCREEN_LIMIT_LEFT, SCREEN_LIMIT_DOWN, 80, 1, 0},

    // 左側バリア（Type=1）、上端から下端まで
    {SCREEN_LIMIT_LEFT, SCREEN_LIMIT_UP + 1, 2, SCREEN_LIMIT_DOWN - SCREEN_LIMIT_UP - 1, 1},

    // 右側バリア（Type=1）、上端から下端まで
    {SCREEN_LIMIT_RIGHT - 2, SCREEN_LIMIT_UP, 2, SCREEN_LIMIT_DOWN - SCREEN_LIMIT_UP, 1},

    {-1, -1, -1, -1, -1} // データの終端
};

// フィールドの初期化：全要素をリセットし、MapDataテーブルに基づいて表面を作成
void InitField()
{
    for (int i = 0; i < FIELD_MAX; i++)
    {
        field[i].Use = false;
    }

    // テーブルに従って表面を作成
    int i = 0;
    while (MapData[i][0] != -1)
    {
        // x, y, width, height, typeを渡す
        CreateField(MapData[i][0], MapData[i][1], MapData[i][2], MapData[i][3], static_cast<int>(MapData[i][4]));
        i++;
    }
}

// フィールドの終了処理（必要な場合）
void FinalizeField()
{
    // 必要に応じてリソースを解放
}

// フィールドの更新（動的なロジックが必要な場合）
void UpdateField()
{
    // 現在は空、必要に応じて更新ロジックを追加可能
}

// アクティブなフィールド要素をすべて描画
void DrawField()
{
    for (int i = 0; i < FIELD_MAX; i++)
    {
        if (field[i].Use)
        {
            float posx = field[i].PositionX;
            float posy = field[i].PositionY;

            // 水平面の描画（Type == 0）
            if (field[i].Type == 0)
            {
                for (int y = 0; y < field[i].Height; y++)
                {
                    gotoxy(static_cast<int>(posx), static_cast<int>(posy));
                    for (int x = 0; x < field[i].Width; x++)
                    {
                        // 暗い灰色のための数値値8（定数ではなく）
                        // 可能な値：BLACK=0, BLUE=1, GREEN=2, CYAN=3, RED=4, MAGENTA=5, BROWN/YELLOW=6,
                        // LIGHTGRAY=7, DARKGRAY=8, LIGHTBLUE=9, LIGHTGREEN=10, LIGHTCYAN=11, LIGHTRED=12,
                        // LIGHTMAGENTA=13, YELLOW=14, WHITE=15
                        textcolor(8); // 8 = DARKGRAY
                        std::cout << "=";
                        textcolor(15); // 15 = WHITE
                    }
                    posy++;
                }
            }
            // 垂直バリアの描画（Type == 1）は削除
        }
    }
}

// 表面作成関数：パラメータを設定し、フィールドオブジェクトをアクティブ化
void CreateField(float x, float y, float w, float h, int type)
{
    for (int i = 0; i < FIELD_MAX; i++)
    {
        if (!field[i].Use)
        {
            field[i].Use = true;
            field[i].PositionX = x;
            field[i].PositionY = y;
            field[i].Width = w;
            field[i].Height = h;
            field[i].Type = type;
            break;
        }
    }
}

// 最初のフィールドオブジェクトへのポインタを返す
OBJECT* GetField()
{
    return &field[0];
}