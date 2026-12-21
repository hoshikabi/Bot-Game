#pragma once
#include <vector>
#include "UI.h"

class Player;
class Enemy;

enum class GameAction {
    None, 
    BackToTitle,
    Clear,
    GameOver
};

class GameScene
{
public:
    GameScene();
    ~GameScene();

    GameScene(const GameScene&) = delete;
    GameScene& operator = (const GameScene&) = delete;

    GameAction Update();
    void Draw() const;

private:
    Player* player;
    std::vector<Enemy*> enemies;

    UI ui; // Åöí«â¡
};
