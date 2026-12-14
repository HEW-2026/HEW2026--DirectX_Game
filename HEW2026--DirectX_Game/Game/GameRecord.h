#pragma once
//==========================================================//
// 【GameRecord.h】シーンをまたいで残す記録(今のステージ、各ステージのタイム)
//==========================================================//
//
// Game が1つ持つ。シーンからは Game::GetInstance()->GetRecord() で取る。
//
// 使い方
//   m_pRecord->Reset();                         // 最初から遊ぶ時(タイトルで決定した時)
//   m_stage.Init(m_pRecord->GetStageFile());    // 今のステージのCSVを読み込む
//   float limit = m_pRecord->GetTimeLimit();    // 今のステージの制限時間(STAGE_NO_TIME_LIMIT なら無し)
//   m_pRecord->SetClearTime(m_playTime);        // クリアした時にタイムを書き込む
//   if (m_pRecord->NextStage()) { 次のステージへ } else { 最後のステージだった(ALL CLEAR) }
//
#include "StageList.h"

struct GameRecord
{
	int stageNo;					// 今のステージ(0〜STAGE_COUNT-1)
	float clearTime[STAGE_COUNT];	// 各ステージのクリアタイム(秒)

	void Reset();					// STAGE 1 に戻し、タイムを全部0にする
	void SetClearTime(float time);	// 今のステージのクリアタイムを書き込む
	bool NextStage();				// 次のステージへ進める。最後のステージの時は進めずに false
	const char* GetStageFile();		// 今のステージのCSVファイル
	float GetTimeLimit();			// 今のステージの制限時間(秒)
};
