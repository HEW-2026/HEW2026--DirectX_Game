#pragma once
//==========================================================//
// 【StageList.h】ステージの一覧(CSVファイルと制限時間)
//==========================================================//
//
// ステージを足す・入れ替える時はこのファイルだけを直す(レベルデザインが直してよい)。
// 番号は 0 から数える(STAGE 1 が 0 番)。
//
#define STAGE_COUNT			(6)		// ステージの数
#define STAGE_NO_TIME_LIMIT	(0.0f)	// 制限時間なし(ボス戦)

// ステージのCSVファイル(今は全部 sample.csv。ステージができたら差し替える)
const char* const STAGE_FILE[STAGE_COUNT] =
{
	"asset/Stage/sample.csv",	// STAGE 1 前進
	"asset/Stage/sample.csv",	// STAGE 2 撃破
	"asset/Stage/sample.csv",	// STAGE 3 連続撃破
	"asset/Stage/sample.csv",	// STAGE 4 回転攻撃
	"asset/Stage/sample.csv",	// STAGE 5 ボス戦
	"asset/Stage/sample.csv",	// STAGE 6 ドリフト
};

// 制限時間(秒。仕様書「ステージ構成」の暫定値)
const float STAGE_TIME_LIMIT[STAGE_COUNT] =
{
	18.0f,					// STAGE 1
	18.0f,					// STAGE 2
	15.0f,					// STAGE 3
	17.0f,					// STAGE 4
	STAGE_NO_TIME_LIMIT,	// STAGE 5(ボスを倒すまで)
	26.0f,					// STAGE 6
};
