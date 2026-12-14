#include "Juice.h"
#include "Config.h"

void Juice::Init(GameTime* pTime, Camera* pCamera)
{
	m_pTime = pTime;
	m_pCamera = pCamera;
	m_chainFrame = 0;
}

void Juice::Update()
{
	// 連続の期限はフレーム数で数える(ヒットストップ中も同じ速さで減らす)
	if (m_chainFrame > 0) {
		m_chainFrame--;
	}
}

void Juice::Play(JuiceParam param)
{
	// 連続に数える物で、期限内なら「連続」の強さにする
	float hitstop = param.hitstop;
	ShakeParam shake = param.shake;
	if (param.isChain && IsChain()) {
		hitstop = param.hitstopChain;
		shake = param.shakeChain;
	}

	m_pTime->StartHitstop(hitstop);
	m_pCamera->Shake(shake);

	// 期限を「ヒットストップが終わってから JUICE_CHAIN_TIME 秒後」まで延ばす
	if (param.isChain) {
		m_chainFrame = (int)((hitstop + JUICE_CHAIN_TIME) * FPS + 0.5f);
	}
}

bool Juice::IsChain()
{
	return m_chainFrame > 0;
}
