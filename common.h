#pragma once

//このファイルは基本的に全てのプログラムにインクルードする

//conioex関連で出てくる警告を無視する
#pragma warning(disable:4311)
#pragma warning(disable:4312)
#pragma warning(disable:4302)


#include "conioex.h"//グレーゾーンな特殊機能を追加
#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <time.h>

#include	"key.h"	//キー入力処理
//#include	"collision.h"

extern HANDLE hConsole;

//ゲームシーンの定義
enum GAMESCENE
{
	SCENE_NONE = 0,
	SCENE_TITLESCENE,
	SCENE_MAINMENU,//なにもなし
	SCENE_TITLE,		//タイトル画面
	SCENE_GAME,			//ゲーム
	SCENE_PANIC,
	SCENE_STOPSIGN,
	SCENE_TYPING,
	SCENE_ARROWS,
	SCENE_FASTTAP,
	SCENE_KIOKU,
	SCENE_GAZE,
	SCENE_INPUT,		//入力
	SCENE_RANKINGS,		//ランキング
	SCENE_RESULT
	
};

struct PlayerRecord {
	std::string classCode;
	std::string nickname;
	int score;
};



//マクロ定義
// 
//画面の端を表す座標を定義 値は適当
#define	SCREEN_LIMIT_UP		(1)
#define	SCREEN_LIMIT_DOWN	(24)
#define	SCREEN_LIMIT_LEFT	(1)
#define	SCREEN_LIMIT_RIGHT	(84)

extern int g_score;
extern int gamescore;



enum ENEMY_MODE {
	ENEMY_FALL = 0,    // летит вниз
	ENEMY_SPLASH,      // разбивается
};


//構造体定義
struct OBJECT
{
	bool	Use;						//使用中フラグ
	int		Mode;						//キャラクターの状態 静止　歩く　ジャンプ

	float	PositionX, PositionY;		//表示座標
	float	PositionXOld, PositionYOld;	//前回の表示座標
	float	VelocityX, VelocityY;		//移動方向

	float	AccelerationX, AccelerationY;	//加速度

	float	Width;	//幅
	float	Height;	//高さ
	int		Type;	//Groundの種類

	int		AnimationFrame;   // Текущий кадр анимации
	float	AnimationTimer;   // Таймер, чтобы переключать кадры не каждый Update

	//キャラクターの向きを表す変数を追加

};


//プロトタイプ宣言

//シーンの切り替え
void	SetScene(GAMESCENE scene);
//シーンの取得
GAMESCENE GetScene();


/*


					 (\|)  o   o (|/)
					    \ __\ /__ /
						 \|  口 |/
						  |		|		
						  /// \\\




*/







