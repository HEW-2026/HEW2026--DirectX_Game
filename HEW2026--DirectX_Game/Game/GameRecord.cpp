#include "GameRecord.h"

void GameRecord::Reset()
{
	stageNo = 0;
	for (int i = 0; i < STAGE_COUNT; i++) {
		clearTime[i] = 0.0f;
	}
}

void GameRecord::SetClearTime(float time)
{
	clearTime[stageNo] = time;
}

bool GameRecord::NextStage()
{
	// 最後のステージなら進めない
	if (stageNo >= STAGE_COUNT - 1) {
		return false;
	}
	stageNo++;
	return true;
}

const char* GameRecord::GetStageFile()
{
	return STAGE_FILE[stageNo];
}

float GameRecord::GetTimeLimit()
{
	return STAGE_TIME_LIMIT[stageNo];
}
