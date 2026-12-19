#include "GameManager.h"
#include"SoundManager.h"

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
	}
}

void GameManager::ChangeScene(Scene next) {
	titleScene.reset();
	gameScene.reset();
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
	}
}
