#pragma once
//==========================================================//
// 【JuiceConfig.h】手触り(打撃感)の数値。Juice：ゲームの気持ちよさを足す演出のこと
//==========================================================//
//
// ヒットストップ・カメラの揺れ・フェードの強さや長さをここにまとめる。プランナーが調整する時はこのファイルだけを直す。
//   ヒットストップ：秒。この間ゲーム内の時間が HITSTOP_SCALE 倍(0.1倍)で進む
//   揺れ方 ：SHAKE_RANDOM(ばらばら)、SHAKE_HORIZONTAL(左右)、SHAKE_VERTICAL(上下)、SHAKE_WAVE(なめらか)
//   揺れ幅 ：ピクセル(画面は 1920×1080)。仕様書の値(画面の高さ720が基準)の1.5倍。カメラを引いても画面上の大きさは同じ
//   時間   ：秒。揺れ幅はこの時間で 0 まで小さくなる
//   連続   ：前の撃破のヒットストップが終わってから0.5秒以内の撃破(Juice.h)
//
// 使い方
//   m_juice.Play(JUICE_KILL);
//
#include "Juice.h"

// 手触り(仕様書 演出仕様③)
//                                  ヒットストップ    揺れ(1体目)                    揺れ(連続)                    連続に数えるか
//                                  1体目   連続
const JuiceParam JUICE_KILL      = { 0.15f, 0.036f, { SHAKE_RANDOM, 18.0f, 0.25f }, { SHAKE_RANDOM,  6.0f, 0.25f }, true  };	// 体当たりで倒した
const JuiceParam JUICE_SPIN_KILL = { 0.25f, 0.06f,  { SHAKE_RANDOM, 36.0f, 0.25f }, { SHAKE_RANDOM, 12.0f, 0.25f }, true  };	// 回転で倒した
const JuiceParam JUICE_ROCK      = { 0.25f, 0.06f,  { SHAKE_RANDOM, 45.0f, 0.4f  }, { SHAKE_RANDOM, 45.0f, 0.4f  }, true  };	// 岩を壊した(揺れは連続でも小さくしない)
const JuiceParam JUICE_DAMAGE    = { 0.18f, 0.18f,  { SHAKE_RANDOM, 21.0f, 0.25f }, { SHAKE_RANDOM, 21.0f, 0.25f }, false };	// 被弾(小さくしない)
const JuiceParam JUICE_BOSS_KILL = { 2.0f,  2.0f,   { SHAKE_RANDOM, 72.0f, 1.8f  }, { SHAKE_RANDOM, 72.0f, 1.8f  }, false };	// ボスを倒した

// シーン切り替えのフェード(秒)。暗くなるまでと、明るくなるまでの両方にこの時間をかける
#define FADE_TIME		(0.5f)
