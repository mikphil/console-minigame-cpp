#pragma once

// field.h

#define CONIOEX
#include "common.h"

#define FIELD_MAX (100)

// フィールド操作のための関数プロトタイプ
void InitField();
void FinalizeField();
void UpdateField();
void DrawField();

// 修正されたフィールド作成関数（表面タイプを指定）
void CreateField(float x, float y, float w, float h, int type);
OBJECT* GetField();