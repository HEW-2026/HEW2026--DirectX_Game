#pragma once
//==========================================================//
// 【GameScene.h】ゲーム本体のシーン
//==========================================================//
//
// 今は Core の使い方を見せるサンプルが入っている(【サンプル】と書いた所)。
// 本番では、サンプルの魚と敵を Player・EnemyManager などのクラスに置き換える。
//
// 1フレームの順番
//   Update：タイマー → 魚(壁・岩に当たって滑る) → 当たり判定(CheckHit) → カメラ
//   Draw  ：描く順番は呼ぶ順ではなく DRAW_LAYER で決まる
//
// シーンに入るたびに new されるので、メンバーは毎回最初の値から始まる。
//
#include "Scene.h"
#include "Object.h"
#include "Action.h"
#include "sound.h"
#include "GameTime.h"
#include "Camera.h"
#include "Juice.h"
#include "DrawUtil.h"
#include "Collider.h"
#include "ColliderList.h"
#include "WallList.h"
#include "Stage.h"
#include "GameRecord.h"
#include "SampleFish.h"

#define SAMPLE_ENEMY_MAX (5) // 【サンプル】敵の数

class GameScene : public Scene
{
public:
	GameScene();	// コンストラクタ(Init を呼ぶ)
	~GameScene();	// デストラクタ(Uninit を呼ぶ)

	void Update();	// 更新
	void Draw();	// 描画

private:
	Action* m_pAction = nullptr;	// 操作
	Sound* m_pSound = nullptr;		// サウンド
	GameTime* m_pTime = nullptr;	// ゲーム内の時間
	GameRecord* m_pRecord = nullptr;	// 記録(クリアタイムを書き込む)

	Stage m_stage;		// ステージ
	Camera m_camera;	// カメラ
	Juice m_juice;		// 手触り(ヒットストップと揺れ)
	DrawUtil m_draw;	// デバッグ表示
	float m_playTime = 0.0f;	// 経過時間(秒。ヒットストップ中はゆっくり進む)

	void Init();	// 初期化
	void Uninit();	// 終了

	// 【サンプル】ここから
	SampleFish m_fish;							// 魚
	Object m_enemyImage;						// 敵の画像(全部の敵で1つを使い回す)
	Object m_rockImage;							// 岩の画像
	Collider m_enemy[SAMPLE_ENEMY_MAX];			// 敵の当たり判定
	bool m_enemyAlive[SAMPLE_ENEMY_MAX] = {};	// 敵が生きているか
	WallList m_rocks;							// 動かない岩(壁と同じで、通り抜けられない)
	ColliderList m_colliders;					// 今フレームの当たり判定の名簿
	float m_damageTime = 0.0f;	// 被弾した後、敵をすり抜ける残り時間(秒)

	void ResetSample();	// 魚・敵・カメラ・時間を最初の状態に戻す
	void CheckHit();	// 魚と敵の当たり判定
	void UpdateCamera();	// カメラを魚に合わせる
	// 【サンプル】ここまで
};
