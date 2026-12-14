#pragma once
//==========================================================//
// 【Juice.h】手触り(ヒットストップと画面の揺れ)をまとめて出す
//==========================================================//
//
// 「1体目」と「連続」で強さを変える(仕様書 F-23)。
//   連続：前の撃破のヒットストップが終わってから JUICE_CHAIN_TIME 秒以内の撃破。倒すたびに期限が延びる
//   被弾やボス撃破は連続に数えない(JuiceParam の isChain を false にする)
// 数値は JuiceConfig.h にまとめてある。
//
// 使い方
//   m_juice.Init(m_pTime, &m_camera);  // シーンの Init で1回(やり直す時も呼ぶ)
//   m_juice.Update();                  // 毎フレーム1回
//   m_juice.Play(JUICE_KILL);          // 敵を倒した時(1体目か連続かは自動で決まる)
//
#include "GameTime.h"
#include "Camera.h"

#define JUICE_CHAIN_TIME (0.5f) // ヒットストップが終わってから、次の撃破を「連続」とみなす秒数

// 手触り1種類分
struct JuiceParam
{
	float hitstop;			// ヒットストップ(秒)
	float hitstopChain;		// 連続の時のヒットストップ(秒)
	ShakeParam shake;		// 揺れ
	ShakeParam shakeChain;	// 連続の時の揺れ
	bool isChain;			// 連続に数えるか(true:撃破、false:被弾・ボス撃破)
};

class Juice
{
public:
	void Init(GameTime* pTime, Camera* pCamera);	// 初期化(連続の記録も消す)
	void Update();						// 更新(毎フレーム1回)
	void Play(JuiceParam param);		// ヒットストップと揺れを出す
	bool IsChain();						// 今撃破したら「連続」になるか

private:
	GameTime* m_pTime = nullptr;	// ゲーム内の時間
	Camera* m_pCamera = nullptr;	// 揺らすカメラ
	int m_chainFrame = 0;			// 「連続」とみなす残りフレーム数(ヒットストップの分も含む)
};
