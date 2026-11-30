#pragma once
//==========================================================//
// 【Camera.h】ワールド(ステージ)のどこを画面に映すかを管理する
//==========================================================//
//
// 座標は2種類ある
//   ワールド座標：ステージの中の位置(ドット)。左下が原点、右が+x、上が+y
//   画面座標    ：Object に渡す位置(画面の中央が原点、右が+x、上が+y、1920×1080)
// ゲームの処理は全部ワールド座標で書き、描く時だけ Camera が画面座標に直す。
// Draw はすぐには描かず、DrawList に予約する(実際に描くのは Game::Draw の最後。DrawList.h)。
//
// 使い方
//   m_camera.SetTarget(pos.x, pos.y);      // 追いかける位置(毎フレーム)
//   m_camera.SetViewScale(1.3f);           // 引く(1.3倍の範囲を映す)
//   m_camera.Shake(SHAKE_RANDOM, 18.0f, 0.25f); // 揺らす(揺れ方、揺れ幅(ピクセル)、時間(秒))
//   m_camera.Shake(SHAKE_KILL);            // 決めておいた揺れ方で揺らす(JuiceConfig.h)
//   m_camera.Update();                     // 毎フレーム1回(カメラを持っているシーンが呼ぶ)
//   m_camera.Draw(&m_image, x, y, w, h, DRAW_LAYER_PLAYER); // Object をワールド座標で描く(描画レイヤーを省くと DRAW_LAYER_CHARACTER)
//   DirectX::XMFLOAT2 world = m_camera.ScreenToWorld(m_pAction->GetMousePos()); // カーソルの位置をワールド座標に
//
#include <DirectXMath.h>
#include "Object.h"
#include "TagLayer.h"

#define CAMERA_FOLLOW_RATE		(6.0f)	// 追いつく速さ(1フレームで残りの距離の 6/60 近づく)
#define CAMERA_ZOOM_OUT_RATE	(3.0f)	// 引く時の速さ(考え方は CAMERA_FOLLOW_RATE と同じ)
#define CAMERA_ZOOM_IN_RATE		(1.2f)	// 戻る時の速さ(引く時より遅くし、ズームの細かい往復を防ぐ)
#define SHAKE_WAVE_SPEED		(0.5f)	// SHAKE_WAVE の1フレームに進む角度(ラジアン)

// 揺れ方
enum SHAKE_TYPE
{
	SHAKE_RANDOM,		// 上下左右にばらばらに揺れる(爆発、敵を倒した時)
	SHAKE_HORIZONTAL,	// 左右だけに揺れる(横からぶつかった時)
	SHAKE_VERTICAL,		// 上下だけに揺れる(重い物が落ちた時)
	SHAKE_WAVE,			// なめらかに揺れる(ボスの叫び、地震)
};

// 揺れの設定(揺れ方・揺れ幅・時間をまとめたもの)
struct ShakeParam
{
	SHAKE_TYPE type;	// 揺れ方
	float power;		// 揺れ幅(ピクセル。引いていても画面上の大きさは同じ)
	float second;		// 収まるまでの時間(秒)
};

class Camera
{
public:
	void Init();	// 初期化
	void Update();	// 更新(毎フレーム1回。ヒットストップ中も普通に動かす)

	void SetTarget(float x, float y);	// 追いかける位置(ワールド座標)
	void SetPos(float x, float y);		// すぐにその位置へ移す(ステージ開始時など)
	void SetFollowRate(float rate);		// 追いつく速さを変える(普段は CAMERA_FOLLOW_RATE)
	void SetViewScale(float scale);		// 映す範囲の倍率の目標(1.0:普通、1.6:1.6倍の範囲を映す)
	// 揺らす(揺れ幅はだんだん小さくなる。今の揺れの方が強ければ、今の揺れを続ける)
	void Shake(SHAKE_TYPE type, float power, float second);
	void Shake(ShakeParam param);
	void SetBounds(float left, float bottom, float right, float top); // この範囲の外を映さない(ステージの大きさ)

	// 座標の変換
	DirectX::XMFLOAT2 WorldToScreen(DirectX::XMFLOAT2 world);	// ワールド座標 → 画面座標
	DirectX::XMFLOAT2 ScreenToWorld(DirectX::XMFLOAT2 screen);	// 画面座標 → ワールド座標
	float WorldToScreenLength(float length);					// ワールドの長さ → 画面の長さ

	// Object をワールド座標で描く予約をする(x, y:中心、width, height:大きさ(ドット)、layer:描画レイヤー)
	// 角度・色・numU/numV は Object に先に設定しておく。画面の外の物は予約しない
	void Draw(Object* pObject, float x, float y, float width, float height, DRAW_LAYER layer = DRAW_LAYER_CHARACTER);

	// 今映している範囲(ワールド座標)。Draw は画面外の物を自動で予約しない
	float GetViewLeft();
	float GetViewRight();
	float GetViewBottom();
	float GetViewTop();

private:
	DirectX::XMFLOAT2 m_pos = { 0.0f, 0.0f };		// 画面の中央に映す位置(ワールド座標)
	DirectX::XMFLOAT2 m_target = { 0.0f, 0.0f };	// 追いかける位置
	DirectX::XMFLOAT2 m_shakeOffset = { 0.0f, 0.0f };	// 揺れでずれている量(ワールド座標)
	float m_viewScale = 1.0f;		// 今の映す範囲の倍率
	float m_followRate = CAMERA_FOLLOW_RATE;	// 追いつく速さ
	float m_viewScaleTarget = 1.0f;	// 目標の映す範囲の倍率
	SHAKE_TYPE m_shakeType = SHAKE_RANDOM;	// 揺れ方
	float m_shakePower = 0.0f;		// 揺れ幅(ピクセル)
	int m_shakeFrame = 0;			// 揺れの残りフレーム数
	int m_shakeFrameMax = 0;		// 揺れ始めた時のフレーム数
	bool m_useBounds = false;		// 範囲の制限を使うか
	float m_boundLeft = 0.0f;		// 範囲の左端
	float m_boundBottom = 0.0f;		// 範囲の下端
	float m_boundRight = 0.0f;		// 範囲の右端
	float m_boundTop = 0.0f;		// 範囲の上端

	float GetScreenScale();		// ワールドの1ドットが画面で何ピクセルか
	void KeepInBounds();		// 範囲の外を映さないように位置を直す
	DirectX::XMFLOAT2 GetBoundedPos(DirectX::XMFLOAT2 pos);	// pos を範囲の外を映さない位置に直したもの
	DirectX::XMFLOAT2 GetShakePixel();	// 今のフレームの揺れ(ピクセル)
	bool IsInView(float x, float y, float radius);	// 中心 x, y・半径 radius の円が、画面に少しでも映るか
};
