#pragma once
#include<memory>
#include"GameScene.h"
#include"TitleScene.h"
#include"Clear.h"
#include"Gameover.h"

enum class Scene
{
	Title,
	Game,
	Clear,
	GameOver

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
	std::unique_ptr<ClearScene>clearScene;
	std::unique_ptr<GameOverScene>gameOverScene;
};

