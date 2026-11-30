#pragma once
//==========================================================//
// 【ResultScene.h】リザルト(ALL CLEAR)。決定でタイトルへ戻る
//==========================================================//
// 今は仮の画面。各ステージのタイムの表示は、数字の画像ができてから足す。
//
#include "Scene.h"
#include "Object.h"
#include "Action.h"
#include "GameRecord.h"

class ResultScene : public Scene
{
public:
	ResultScene();	// コンストラクタ(Init を呼ぶ)
	~ResultScene();	// デストラクタ(Uninit を呼ぶ)

	void Update();	// 更新
	void Draw();	// 描画

private:
	Action* m_pAction = nullptr;		// 操作
	GameRecord* m_pRecord = nullptr;	// 各ステージのタイム(数字の画像ができたら表示する)
	Object m_image;						// 仮のリザルト画像

	void Init();	// 初期化
	void Uninit();	// 終了
};
