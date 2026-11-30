#pragma once
//==========================================================//
// 【Game.h】ゲーム全体。共通の物(入力・音・時間・操作・記録)を持ち、シーンを切り替える
//==========================================================//
//
// どこからでも Game::GetInstance() で共通の物を使える(DX22 資料11「シーン遷移」)
//   Action* pAction = Game::GetInstance()->GetAction();
//   Game::GetInstance()->ChangeScene(SCENE_RESULT);   // 次のシーンを予約する
//
// シーンの切り替えの流れ(フェードが終わるまで次へ進まない)
//   ChangeScene で予約 → フェードアウト(この間シーンの Update は止める)
//   → 覆いきったら今のシーンを delete、次のシーンを new
//   → フェードイン(この間ボタンは無視する) → 普通に進む
//
// 新しいシーンを足す時
//   1. SceneID.h に SCENE_〜 を足す
//   2. Scene を継承したクラスを作る(TitleScene を参考にする)
//   3. Game.cpp の CreateScene に case を足す
//
#include "Object.h"
#include "input.h"
#include "sound.h"
#include "GameTime.h"
#include "Action.h"
#include "Fade.h"
#include "SceneID.h"
#include "Scene.h"
#include "GameRecord.h"

class Game {
private:
	static Game* m_pInstance;	//ゲームのインスタンス(main.cpp の game)

	Input input; //キー入力
	Sound sound; //サウンド

	GameTime m_time;	//ゲーム内の時間
	Action m_action;	//操作
	Fade m_fade;		//フェード
	GameRecord m_record = {};	//シーンをまたいで残す記録

	Scene* m_pScene = nullptr;			//今のシーン
	SCENE_ID m_nextScene = SCENE_NONE;	//予約された次のシーン

	Scene* CreateScene(SCENE_ID id);	//シーンを new する
	void SwitchScene();					//今のシーンを delete して、予約されたシーンを new する

public:
	void Init(HWND hWnd); // 初期化
	void Update();        // 更新
	void Draw();          // 描画
	void Uninit();        // 終了

	static Game* GetInstance();	// ゲームのインスタンスを取得

	void ChangeScene(SCENE_ID next);	// 次のシーンを予約する(フェード中や、もう予約がある時は無視する)

	Action* GetAction();		// 操作
	Sound* GetSound();			// サウンド
	GameTime* GetTime();		// ゲーム内の時間
	Fade* GetFade();			// フェード(シーンの中で演出に使う時)
	GameRecord* GetRecord();	// シーンをまたいで残す記録
};
