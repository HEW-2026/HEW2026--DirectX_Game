#pragma once
//==========================================================//
// 【JuiceConfig.h】手触り(打撃感)の数値。Juice：ゲームの気持ちよさを足す演出のこと
//==========================================================//
//
// カメラの揺れ・ヒットストップ・フェードの強さや長さをここにまとめる。プランナーが調整する時はこのファイルだけを直す。
//   揺れ方 ：SHAKE_RANDOM(ばらばら)、SHAKE_HORIZONTAL(左右)、SHAKE_VERTICAL(上下)、SHAKE_WAVE(なめらか)
//   揺れ幅 ：ピクセル(画面は 1920×1080)。カメラを引いていても画面上の大きさは同じ
//   時間   ：秒。揺れ幅はこの時間で 0 まで小さくなる
//
// 使い方
//   m_camera.Shake(SHAKE_KILL);
//   m_pTime->StartHitstop(HITSTOP_KILL);
//
#include "Camera.h"

// カメラの揺れ                    揺れ方          揺れ幅   時間(秒)
const ShakeParam SHAKE_KILL   = { SHAKE_RANDOM,  18.0f,  0.25f };	// 敵を倒した時
const ShakeParam SHAKE_DAMAGE = { SHAKE_RANDOM,  21.0f,  0.25f };	// 敵にぶつかった時

// ヒットストップ(秒)
#define HITSTOP_KILL	(0.15f)	// 敵を倒した時
#define HITSTOP_DAMAGE	(0.18f)	// 敵にぶつかった時

// シーン切り替えのフェード(秒)。暗くなるまでと、明るくなるまでの両方にこの時間をかける
#define FADE_TIME		(0.5f)
