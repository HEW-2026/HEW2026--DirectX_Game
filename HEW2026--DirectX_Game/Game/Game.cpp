#include "Game.h"
#include "Config.h"
#include "DrawList.h"
#include "JuiceConfig.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "ResultScene.h"

Game* Game::m_pInstance = nullptr; // ゲームのインスタンス

void Game::Init(HWND hWnd)
{
	m_pInstance = this;

	RendererInit(hWnd); // DirectXを初期化

	sound.Init();                   // サウンドを初期化
	sound.Play(SOUND_LABEL_BGM000); // BGMを再生

	m_time.Init();               // ゲーム内の時間を初期化
	m_action.Init(hWnd, &input); // 操作を初期化
	m_fade.Init();               // フェードを初期化

	m_record = {};               // 記録を空にする(全部0)

	// タイトルから始める(黒からフェードイン)
	m_nextScene = SCENE_TITLE;
	SwitchScene();
}

void Game::Update(void)
{
	input.Update();    // キー入力を更新
	m_time.Update();   // ゲーム内の時間を更新
	m_action.Update(); // 操作を更新
	m_fade.Update();   // フェードを進める

	switch (m_fade.GetState()) {
	case FADE_OUT:
		// 覆っている間はシーンを止める(クリアタイムなどが進まないように)
		break;
	case FADE_COVERED:
		// 覆いきったらシーンを切り替える
		SwitchScene();
		break;
	default:
		// FADE_NONE、FADE_IN の間はシーンを進める
		m_pScene->Update();
		break;
	}

	// 次のシーンが予約されたらフェードアウトを始める
	if (m_nextScene != SCENE_NONE && m_fade.GetState() == FADE_NONE) {
		m_fade.StartOut(FADE_TIME);
	}
}

void Game::Draw(void)
{
	RendererDrawStart(); // 描画開始

	m_pScene->Draw();     // 今のシーンを描く
	g_drawList.DrawAll(); // 予約した物を描画レイヤーの順に描く
	m_fade.Draw();        // フェードは一番手前に描く

	RendererDrawEnd();   // 描画終了
}

void Game::Uninit(void)
{
	delete m_pScene;   // 今のシーンを終了
	m_pScene = nullptr;
	m_fade.Uninit();   // フェードを終了

	sound.Uninit();    // サウンドを終了
	RendererUninit();  // DirectXを終了
	m_pInstance = nullptr;
}

Game* Game::GetInstance()
{
	return m_pInstance;
}

void Game::ChangeScene(SCENE_ID next)
{
	// フェード中や、もう予約がある時は無視する(途中で別のシーンに切り替わらないように)
	if (m_fade.IsFading() || m_nextScene != SCENE_NONE) {
		return;
	}
	m_nextScene = next;
}

Scene* Game::CreateScene(SCENE_ID id)
{
	switch (id) {
	case SCENE_TITLE:	return new TitleScene;
	case SCENE_GAME:	return new GameScene;
	case SCENE_RESULT:	return new ResultScene;
	default:			return nullptr;
	}
}

void Game::SwitchScene()
{
	// 今のシーンを終了する(デストラクタで Uninit が呼ばれる)
	delete m_pScene;

	// 予約されたシーンを作る(コンストラクタで Init が呼ばれる。画像の読み込みもここ)
	m_pScene = CreateScene(m_nextScene);
	m_nextScene = SCENE_NONE;

	// 前のシーンで押したボタンを持ち越さず、フェードインが終わるまでボタンを無視する
	m_action.ResetInput((int)(FADE_TIME * FPS + 0.5f));

	m_fade.StartIn(FADE_TIME);
}

Action* Game::GetAction() { return &m_action; }
Sound* Game::GetSound() { return &sound; }
GameTime* Game::GetTime() { return &m_time; }
Fade* Game::GetFade() { return &m_fade; }
GameRecord* Game::GetRecord() { return &m_record; }
