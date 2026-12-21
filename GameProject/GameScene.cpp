
#include "GameScene.h"
#include "Enemy.h"
#include "Player.h"
#include "StageMap.h"
#include "DxLib.h"
#include "Config.h"
#include <cstdlib>

GameScene::GameScene() : player(new Player())
{
    StageMap::GetInstance().Init();
    StageMap::GetInstance().LosdStage();

    for (int i = 0; i < Config::ENEMY_COUNT; i++)
    {
        // 出現する場所をランダムに決める
        int x = 100 + std::rand() % 1720;
        int y = 100 + std::rand() % 880;

        // 壁の中だったら選び直す
        // 32はEnemyの半径
        while (Enemy::IsWall(x, y, 32) == true)
        {
            x = 100 + std::rand() % 1720;
            y = 100 + std::rand() % 880;
        }

        enemies.push_back(new Enemy(x, y));
    }

    // ★追加：タイマーの初期化
    ui.Reset();
}

GameScene::~GameScene()
{
    delete player;

    for (Enemy* e : enemies)
    {
        delete e;
    }

    enemies.clear();
}

GameAction GameScene::Update()
{
    if (CheckHitKey(KEY_INPUT_ESCAPE))
    {
        return GameAction::BackToTitle;
    }

    player->Update(enemies);
    // ★追加：残り時間の更新
    ui.Update();

    int freeEnemyCount = 0;

    for (Enemy* e : enemies)
    {
        if (e->IsFree())
        {
            freeEnemyCount++;
        }
    }

    for (Enemy* e : enemies)
    {
        e->Update(*player, freeEnemyCount);
    }

    for (size_t i = 0; i < enemies.size(); ++i)
    {
        for (size_t j = 0; j < enemies.size(); ++j)
        {
            if (i != j)
                enemies[i]->CheckHitEnemy(*enemies[j], *player);
        }
    }
    if (player->GetHandCount() >= 10) {
        return GameAction::Clear;
    }
    if (ui.GetRemainingTime() <= 0) {
        return GameAction::GameOver;
    }
   

    return GameAction::None;
}

void GameScene::Draw() const
{
    StageMap::GetInstance().Draw();

    player->Update(
        const_cast<std::vector<Enemy*>&>(enemies)
    );

    for (Enemy* e : enemies)
    {
        e->Draw();
    }

    // ★追加：残り時間の表示
    ui.Draw();
}
