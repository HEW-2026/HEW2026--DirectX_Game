#pragma once
//==========================================================//
// 【Fade.h】画面全体を色で覆うフェード
//==========================================================//
//
// シーンの切り替えでは Game が使う(シーンから呼ぶ必要はない)。
//   FADE_NONE → StartOut → FADE_OUT → FADE_COVERED → StartIn → FADE_IN → FADE_NONE
// 時間はフレーム数で数えるので、ヒットストップ中も遅くならない。
//
// 使い方
//   m_fade.Init();
//   m_fade.StartOut(0.5f);                          // 0.5秒で画面を覆う
//   m_fade.Update();                                // 毎フレーム1回
//   if (m_fade.GetState() == FADE_COVERED) { ... }  // 覆いきったか
//   m_fade.StartIn(0.5f);                           // 0.5秒で覆いを外す
//   m_fade.Draw();                                  // 全部描いた後に呼ぶ(一番手前に描く)
//
#include "Object.h"

// フェードの状態
enum FADE_STATE
{
	FADE_NONE,		// 何もしていない(画面が見えている)
	FADE_OUT,		// 覆っている途中
	FADE_COVERED,	// 覆いきった(StartIn を呼ぶまでこのまま)
	FADE_IN,		// 覆いを外している途中
};

class Fade
{
public:
	void Init();	// 初期化(色は黒)
	void Update();	// 更新(毎フレーム1回)
	void Draw();	// 描画(画面座標で画面全体に描く)
	void Uninit();	// 終了

	void StartOut(float second);	// 画面を覆い始める(second:覆いきるまでの秒数)
	void StartIn(float second);		// 覆いを外し始める(覆っていなくても、覆った状態から始める)
	void SetColor(float r, float g, float b);	// フェードの色(0.0〜1.0)

	FADE_STATE GetState();	// 今の状態
	bool IsFading();		// FADE_NONE 以外か

private:
	Object m_image;					// 画面全体を覆う白い画像(SetColor で色を付ける)
	FADE_STATE m_state = FADE_NONE;	// 今の状態
	int m_frame = 0;				// 今の状態の残りフレーム数
	int m_frameMax = 0;				// 今の状態を始めた時のフレーム数
	float m_alpha = 0.0f;			// 覆う濃さ(0.0:透明、1.0:完全に覆う)
	float m_red = 0.0f;				// 色
	float m_green = 0.0f;
	float m_blue = 0.0f;
};
