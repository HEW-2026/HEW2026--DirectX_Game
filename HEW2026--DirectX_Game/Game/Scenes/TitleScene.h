#pragma once
//==========================================================//
// 【TitleScene.h】タイトル(説明画面)。決定でゲームへ進む
//==========================================================//
// 今は仮の画面(画像を1枚表示するだけ)。説明画面の画像ができたら差し替える。
//
#include "Scene.h"
#include "Object.h"
#include "Action.h"

class TitleScene : public Scene
{
public:
	TitleScene();	// コンストラクタ(Init を呼ぶ)
	~TitleScene();	// デストラクタ(Uninit を呼ぶ)

	void Update();	// 更新
	void Draw();	// 描画

private:
	Action* m_pAction = nullptr;	// 操作
	Object m_image;					// 仮のタイトル画像
	int m_frame = 0;				// 経過フレーム数(点滅に使う)

	void Init();	// 初期化
	void Uninit();	// 終了
};
