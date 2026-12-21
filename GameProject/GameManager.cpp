#include "GameManager.h"
#include"SoundManager.h"
#include"DxLib.h"

GameManager::GameManager(int screenW, int screenH) : screenW(screenW),screenH(screenH), currentScene(Scene::Title) {
	ChangeScene(Scene::Title);
}

bool GameManager::Update() {
	switch (currentScene)
	{
	case Scene::Title: {
		TitleAction action = titleScene->Update();
		if (action == TitleAction::Start) {
			ChangeScene(Scene::Game);
		}
		else if (action == TitleAction::Exit) {
			return false;
		}
		break;
	}
	
	case Scene::Game: {
		GameAction action = gameScene->Update();
		if (action == GameAction::BackToTitle) {
			ChangeScene(Scene::Title);
		}
		else if (action == GameAction::Clear) {
			ChangeScene(Scene::Clear);
		}
		else if (action == GameAction::GameOver) {
			ChangeScene(Scene::GameOver);
		}
		break;
	}
	case Scene::Clear: {
		clearScene->Update();
		// 例：Enterキーなどでタイトルに戻る場合
		if (CheckHitKey(KEY_INPUT_RETURN)) ChangeScene(Scene::Title);
		break;
	}
	case Scene::GameOver: {
		gameOverScene->Update();
		// 例：Enterキーなどでタイトルに戻る場合
		if (CheckHitKey(KEY_INPUT_RETURN)) ChangeScene(Scene::Title);
		break;
	}
	}
	return true;
}

void GameManager::Draw()const {
	switch (currentScene)
	{
	case Scene::Title:
		titleScene->Draw();
		break;
	case Scene::Game:
		gameScene->Draw();
		break;
	case Scene::Clear: 
		clearScene->Draw();
		break;
	case Scene::GameOver: 
		gameOverScene->Draw();
		break;
	}
}

void GameManager::ChangeScene(Scene next) {
	titleScene.reset();
	gameScene.reset();
	clearScene.reset();
	gameOverScene.reset();
	currentScene = next;

	switch (next)
	{
	case Scene::Title:
		titleScene = std::make_unique<TitleScene>(screenW, screenH);
		break;
	case Scene::Game:
		gameScene = std::make_unique<GameScene>();
		SoundManager::GetInstance().PlayBgm(BgmId::Game);
		break;
	case Scene::Clear:
		clearScene = std::make_unique<ClearScene>();
		clearScene->Init();
		break;
	case Scene::GameOver:
		gameOverScene = std::make_unique<GameOverScene>();
		gameOverScene->Init();
		break;
	}
}
