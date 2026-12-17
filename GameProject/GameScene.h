#pragma once
#include<vector>

class Player;
class Enemy;

enum class GameAction {
	None, BackToTitle
};

class GameScene
{
public:
	GameScene();
	~GameScene();

	GameScene(const GameScene&) = delete;
	GameScene& operator = (const GameScene&) = delete;

	GameAction Update();
	void Draw()const;
private:
	Player* player;
	std::vector<Enemy*> enemies;
};

