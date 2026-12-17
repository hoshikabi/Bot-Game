#pragma once
#include<memory>
#include"GameScene.h"
#include"TitleScene.h"

enum class Scene
{
	Title,
	Game
};
class GameManager
{
public:
	GameManager(int screenW, int screenH);

	bool Update();
	void Draw()const;
private:
	void ChangeScene(Scene next);

	int screenW;
	int screenH;
	Scene currentScene;
	std::unique_ptr<TitleScene>titleScene;
	std::unique_ptr<GameScene>gameScene;
};

