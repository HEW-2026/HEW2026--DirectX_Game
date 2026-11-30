#pragma once
//==========================================================//
// 【Scene.h】シーンの基底クラス(DX22 資料11「シーン遷移」)
//==========================================================//
//
// タイトル・ゲーム・リザルトは、このクラスを継承して作る。
// Game は Scene* として持ち、どのシーンでも同じように Update と Draw を呼ぶ。
//
// 作り方(TitleScene を参考にする)
//   ・コンストラクタで Init、デストラクタで Uninit を呼ぶ(Game が new / delete する)
//   ・次のシーンへ進む時は Game::GetInstance()->ChangeScene(SCENE_RESULT) を呼ぶ
//     (すぐには切り替わらない。フェードアウトが終わってから切り替わる)
//
class Scene
{
public:
	Scene();			// コンストラクタ
	virtual ~Scene();	// デストラクタ(派生クラスのデストラクタも呼ばれるように virtual にする)

	virtual void Update() = 0;	// 更新(純粋仮想関数)
	virtual void Draw() = 0;	// 描画(純粋仮想関数)
};
